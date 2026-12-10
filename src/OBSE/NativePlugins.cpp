#include "OBSE/obse_prefix.h"
// Native plugin loader: the libraries in viblivion/plugins next to the executable, in name order, each checked against
// this build (PluginABI.h) before its entry points are looked up. Loaded plugins stay loaded until exit.
#include "OBSE/NativePlugins.h"
#include "OBSE/PluginABI.h"
#include "OBSE/Settings.h"

#if !defined(_WIN32) && !defined(__SWITCH__)
#include <dirent.h>
#include <dlfcn.h>
#endif

namespace
{
#if defined(_WIN32)
	const char kSeparator = '\\';
	const char* const kExtension = ".dll";
#elif defined(__APPLE__)
	const char kSeparator = '/';
	const char* const kExtension = ".dylib";
#else
	const char kSeparator = '/';
	const char* const kExtension = ".so";
#endif

#ifndef __SWITCH__
	// <exe dir>/viblivion/plugins, where the Windows build also keeps its own DLLs.
	std::string PluginDirectory()
	{
		char acExe[MAX_PATH];
		DWORD uiLen = GetModuleFileNameA(0, acExe, sizeof(acExe));
		if (!uiLen || uiLen >= sizeof(acExe))
			return std::string();
		std::string kDir(acExe, uiLen);
		size_t uiSlash = kDir.find_last_of("\\/");
		if (uiSlash == std::string::npos)
			return std::string();
		kDir.resize(uiSlash + 1);
		kDir += "viblivion";
		kDir += kSeparator;
		kDir += "plugins";
		return kDir;
	}

	bool HasExtension(const char* apName)
	{
		size_t uiLen = strlen(apName), uiExt = strlen(kExtension);
		return uiLen > uiExt && !_stricmp(apName + uiLen - uiExt, kExtension);
	}

	// Full paths of the libraries in the directory, sorted so the load order doesn't depend on the file system.
	std::vector<std::string> ListLibraries(const std::string& akDir)
	{
		std::vector<std::string> kPaths;
#ifdef _WIN32
		WIN32_FIND_DATAA kFind;
		HANDLE hFind = FindFirstFileA((akDir + kSeparator + '*' + kExtension).c_str(), &kFind);
		if (hFind == INVALID_HANDLE_VALUE)
			return kPaths;
		do
		{
			if (!(kFind.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && HasExtension(kFind.cFileName))
				kPaths.push_back(akDir + kSeparator + kFind.cFileName);
		} while (FindNextFileA(hFind, &kFind));
		FindClose(hFind);
#else
		DIR* pDir = opendir(akDir.c_str());
		if (!pDir)
			return kPaths;
		while (dirent* pEntry = readdir(pDir))
			if (pEntry->d_name[0] != '.' && HasExtension(pEntry->d_name))
				kPaths.push_back(akDir + kSeparator + pEntry->d_name);
		closedir(pDir);
#endif
		std::sort(kPaths.begin(), kPaths.end());
		return kPaths;
	}

	// The plugin's own folder is searched for its dependencies, then the process's usual directories.
	void* OpenModule(const std::string& akPath, std::string& akError)
	{
#ifdef _WIN32
		HMODULE hModule = LoadLibraryExA(akPath.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
		if (!hModule)
			akError = "LoadLibraryEx error " + std::to_string(GetLastError());
		return hModule;
#else
		void* pModule = dlopen(akPath.c_str(), RTLD_NOW | RTLD_LOCAL);
		if (!pModule)
		{
			const char* pError = dlerror();
			akError = pError ? pError : "dlopen failed";
		}
		return pModule;
#endif
	}

	void* FindSymbol(void* apModule, const char* apName)
	{
#ifdef _WIN32
		return (void*)GetProcAddress((HMODULE)apModule, apName);
#else
		return dlsym(apModule, apName);
#endif
	}

	void CloseModule(void* apModule)
	{
#ifdef _WIN32
		FreeLibrary((HMODULE)apModule);
#else
		dlclose(apModule);
#endif
	}

	// Why the library can't run in this build, or empty when it can.
	std::string CheckABI(const TES4PluginABI* apABI)
	{
		char acReason[160];
		if (!apABI)
			return "no " TES4_PLUGIN_SYMBOL_ABI " export (not built with TES4_PLUGIN_DECLARE_ABI)";
		if (apABI->size < sizeof(TES4PluginABI) || apABI->apiVersion != kTES4PluginABI.apiVersion)
		{
			snprintf(acReason, sizeof(acReason), "plugin API version %u, this build has %u", apABI->apiVersion,
				kTES4PluginABI.apiVersion);
			return acReason;
		}
		if (apABI->layoutHash != kTES4PluginABI.layoutHash)
		{
			snprintf(acReason, sizeof(acReason), "built against other game headers (layout %08X, this build %08X)",
				apABI->layoutHash, kTES4PluginABI.layoutHash);
			return acReason;
		}
		return std::string();
	}
#endif
}

namespace NativePlugins
{
	std::vector<Library> Open()
	{
		std::vector<Library> kLibraries;
#ifndef __SWITCH__	// one static executable: nothing to load
		if (!LoadNativePlugins)
			return kLibraries;
		std::string kDir = PluginDirectory();
		_MESSAGE("native plugins: %s", kDir.c_str());
		for (const std::string& kPath : ListLibraries(kDir))
		{
			std::string kError;
			void* pModule = OpenModule(kPath, kError);
			if (!pModule)
			{
				_WARNING("native plugin %s: %s", kPath.c_str(), kError.c_str());
				continue;
			}
			std::string kReason = CheckABI((const TES4PluginABI*)FindSymbol(pModule, TES4_PLUGIN_SYMBOL_ABI));
			Library kLibrary = { pModule, kPath,
				reinterpret_cast<_OBSEPlugin_Query>(FindSymbol(pModule, TES4_PLUGIN_SYMBOL_QUERY)),
				reinterpret_cast<_OBSEPlugin_Load>(FindSymbol(pModule, TES4_PLUGIN_SYMBOL_LOAD)) };
			if (kReason.empty() && (!kLibrary.pQuery || !kLibrary.pLoad))
				kReason = "no " TES4_PLUGIN_SYMBOL_QUERY " or " TES4_PLUGIN_SYMBOL_LOAD " export";
			if (!kReason.empty())
			{
				_WARNING("native plugin %s not loaded: %s", kPath.c_str(), kReason.c_str());
				CloseModule(pModule);
				continue;
			}
			kLibraries.push_back(kLibrary);
		}
#endif
		return kLibraries;
	}

	void Close(const Library& akLibrary)
	{
#ifndef __SWITCH__
		CloseModule(akLibrary.pModule);
#endif
	}
}
