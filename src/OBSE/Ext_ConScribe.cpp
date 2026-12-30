#include "OBSE/obse_prefix.h"
#include "OBSE/Ext_ConScribe.h"
#include "OBSE/GameAPI.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/PluginAPI.h"
#include <atomic>
#include <ctime>
#include <fstream>
#include <mutex>

namespace
{
OBSESerializationInterface* s_serialization;
OBSEArrayVarInterface* s_arrays;
OBSEScriptInterface* s_script;

struct Settings
{
	std::string mode;
	std::vector<std::string> includes;
	bool exclude;
	std::string timeFormat;
	int backups;
	std::string root;
	bool persist;
};

Settings s_settings;
std::ofstream s_diagnostic;
std::ofstream s_console;
std::mutex s_consoleLock;
std::atomic<bool> s_capturing;
UInt32 s_instance;

#ifdef _WIN32
constexpr size_t kMaxLogPath = MAX_PATH;
#else
constexpr size_t kMaxLogPath = 1024;
#endif

// The Win32 file calls accept Windows paths on every platform; standard streams need the host's form.
std::string StreamPath(const std::string& path)
{
#ifdef _WIN32
	return path;
#else
	return port::ResolvePathTemp(path.c_str());
#endif
}

bool OpenOutput(std::ofstream& stream, const std::string& path, std::ios::openmode mode = std::ios::out)
{
#ifndef _WIN32
	// Touch through port::OpenFile first so FilesPosix's UnderData directory cache records new files.
	if (FILE* touched = fopen(path.c_str(), (mode & std::ios::app) ? "a" : "w"))
		fclose(touched);
#endif
	stream.open(StreamPath(path), mode);
	return stream.is_open();
}

std::string SanitizeFileName(std::string text)
{
	for (char& ch : text)
		if (strchr("\\/:*?\"<>|", ch))
			ch = '-';
	return text;
}

void ReadSettings(const std::string& data)
{
	const std::string plugins = data + "OBSE\\Plugins\\";
	const std::string ini = plugins + "ConScribe.ini";
	std::ofstream defaults;
	if (!std::ifstream(StreamPath(ini)))
	{
		CreateDirectoryA((data + "OBSE").c_str(), nullptr);
		CreateDirectoryA(plugins.c_str(), nullptr);
		OpenOutput(defaults, ini);
	}

	auto read = [&](const char* section, const char* key, const char* fallback) -> std::string
	{
		if (defaults.is_open())
		{
			defaults << key << '=' << fallback << '\n';
			return fallback;
		}
		char value[512];
		GetPrivateProfileStringA(section, key, fallback, value, sizeof(value), ini.c_str());
		return value;
	};

	if (defaults.is_open())
		defaults << "[ConsoleLog]\n";
	s_settings.mode = read("ConsoleLog", "ScribeMode", "Static");
	std::istringstream includes(read("ConsoleLog", "Includes", ""));
	s_settings.includes.clear();
	for (std::string token; std::getline(includes, token, ';'); )
		s_settings.includes.push_back(token);
	s_settings.exclude = !read("ConsoleLog", "Excludes", "").empty();

	if (defaults.is_open())
		defaults << "\n[General]\n";
	s_settings.timeFormat = read("General", "TimeFormat", "%m-%d-%Y %H-%M-%S");
	s_settings.backups = atoi(read("General", "LogBackups", "-1").c_str());
	s_settings.root = read("General", "RootDirectory", "Default");
	if (!_stricmp(s_settings.root.c_str(), "Default"))
		s_settings.root = data;
	s_settings.persist = atoi(read("General", "SaveDataToCoSave", "1").c_str()) != 0;
}

constexpr char kLogs[] = "ConScribe Logs\\";
constexpr char kMod[] = "Per-Mod\\";
constexpr char kScript[] = "Per-Script\\";
constexpr char kStatic[] = "Static Log.log";

bool EnsureDirectory(const std::string& path)
{
	if (CreateDirectoryA(path.c_str(), nullptr))
		return true;
	DWORD attributes = GetFileAttributesA(path.c_str());
	return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

void RotateLogs(const std::string& directory, const char* pattern)
{
	if (s_settings.backups == -1)
		return;

	const int limit = (std::min)(s_settings.backups, 5);
	WIN32_FIND_DATAA entry;
	HANDLE search = FindFirstFileA((directory + pattern).c_str(), &entry);
	if (search == INVALID_HANDLE_VALUE)
		return;
	do
	{
		if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			continue;
		const std::string name = entry.cFileName;
		const std::string original = directory + name;
		// Script files deliberately share the stem before the first period.
		const std::string backup = directory + name.substr(0, name.find('.')) + ".log";
		int suffix = 0;
		while (suffix <= limit && !std::ifstream(StreamPath(backup + std::to_string(suffix))))
			++suffix;
		if (suffix == limit)
			DeleteFileA(original.c_str());
		else
		{
			const std::string target = backup + std::to_string(suffix > limit ? 0 : suffix + 1);
			MoveFileExA(original.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING);
		}
	} while (FindNextFileA(search, &entry));
	FindClose(search);
}

std::string LocalTime()
{
	time_t now = time(nullptr);
	tm local;
	char text[256];
#ifdef _WIN32
	const bool converted = !localtime_s(&local, &now);
#else
	const bool converted = localtime_r(&now, &local) != nullptr;
#endif
	if (!converted || !strftime(text, sizeof(text), s_settings.timeFormat.c_str(), &local))
		return {};
	return text;
}

void OpenConsole(const std::string& directory)
{
	if (s_console.is_open())
		s_console.close();
	std::string name = !_stricmp(s_settings.mode.c_str(), "Static") ? kStatic : "Log of " + SanitizeFileName(LocalTime()) + ".log";
	s_capturing = OpenOutput(s_console, directory + name);
	if (!s_capturing)
		s_diagnostic << "Cannot open " << directory << name << std::endl;
}

bool StartLogging()
{
	OpenOutput(s_diagnostic, "ConScribe.log");
	for (int i = 0; !s_diagnostic.is_open() && i < 5; ++i)
		OpenOutput(s_diagnostic, "ConScribe.log" + std::to_string(i));

	// Only startup supplies a missing separator on a custom root.
	std::string directory = s_settings.root;
	if (!directory.empty() && directory.back() != '\\' && directory.back() != '/')
		directory += '\\';
	directory += kLogs;
	if (!EnsureDirectory(directory) || !EnsureDirectory(directory + kMod) || !EnsureDirectory(directory + kScript))
	{
		s_diagnostic << "Cannot create log directories under " << directory << std::endl;
		return false;
	}
	RotateLogs(directory + kScript, "*.log");
	RotateLogs(directory + kMod, "*.log");
	RotateLogs(directory, kStatic);
	s_diagnostic << "ConScribe 10.0 logging to " << directory << std::endl;
	std::lock_guard lock(s_consoleLock);
	OpenConsole(directory);
	return true;
}

void ConsoleLoad()
{
	std::lock_guard lock(s_consoleLock);
	++s_instance;
	if (!_stricmp(s_settings.mode.c_str(), "PerLoad"))
		OpenConsole(s_settings.root + kLogs);
	else if (s_console.is_open())
	{
		const std::string time = LocalTime();
		const std::string rule(28 + time.size(), '=');
		s_console << rule << "\nGame Instance : " << s_instance << " | Time : " << time << '\n' << rule << std::endl;
	}
}

bool AcceptConsoleLine(const char* text)
{
	// v10 searches Includes again when Excludes is set, rejecting every passing line.
	// Treat an empty Includes in that second search as an empty (matching) token.
	if (s_settings.exclude)
		return false;
	const auto& tokens = s_settings.includes;
	return tokens.empty() || std::any_of(tokens.begin(), tokens.end(),
		[text](const std::string& token) { return strstr(text, token.c_str()) != nullptr; });
}
}

bool ConScribe_IsCapturing()
{
	return s_capturing;
}

void ConScribe_OnConsolePrint(const char* apText)
{
	if (!s_capturing || !apText || !AcceptConsoleLine(apText))
		return;
	std::lock_guard lock(s_consoleLock);
	s_console << apText << std::endl;
}

namespace
{
constexpr UInt32 kNoDefault = 0xFFFFFFFF;

struct Logs
{
	std::vector<std::string> names;
	UInt32 selected = kNoDefault;

	const char* Default() const
	{
		return selected < names.size() ? names[selected].c_str() : nullptr;
	}

	UInt32 Find(const char* name) const
	{
		for (UInt32 i = 0; i < names.size(); ++i)
			if (!_stricmp(names[i].c_str(), name))
				return i;
		return kNoDefault;
	}
};

// GetNthModName supplies the canonical spelling for both scripts and co-save owners.
std::map<std::string, Logs> s_registry;

const char* Owner(Script* scriptObj)
{
	UInt32 modIdx = scriptObj ? scriptObj->GetFormID() >> 24 : 0xFF;
	return modIdx != 0xFF ? GetNthModName(modIdx) : nullptr;
}

bool ValidName(const char* name)
{
	return !strpbrk(name, "\\/*:?\"<>;|.");
}

bool Registered(const char* name)
{
	for (const auto& [owner, logs] : s_registry)
		if (logs.Find(name) != kNoDefault)
			return true;
	return false;
}

std::string ModPath(const char* name)
{
	return s_settings.root + kLogs + kMod + name + ".log";
}

const char* ResolveName(const char* owner, const char* name, bool allowDefault)
{
	auto it = s_registry.find(owner);
	if (it == s_registry.end())
		return nullptr;
	const Logs& logs = it->second;
	if (allowDefault && !strcmp(name, "*.*"))
		return logs.Default();
	UInt32 index = logs.Find(name);
	return index == kNoDefault ? nullptr : logs.names[index].c_str();
}

bool Cmd_RegisterLog_Execute(COMMAND_ARGS)
{
	result = -1;
	const char* owner = Owner(scriptObj);
	char name[kMaxMessageLength];
	UInt32 select = 0;
	if (!owner || !s_script->ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 22, &select))
		return true;
	if (!ValidName(name) || Registered(name))
		return true;

	Logs& logs = s_registry[owner];
	logs.names.emplace_back(name);
	if (select)
		logs.selected = (UInt32)logs.names.size() - 1;
	result = 0;
	return true;
}

void DeleteModFile(const char* name)
{
	// Ordinary deletion is also allowed without a registration. Never accept a path here.
	if (!name || strpbrk(name, "\\/:") || strstr(name, ".."))
		return;
	const std::string path = ModPath(name);
	if (path.size() < kMaxLogPath)
		DeleteFileA(path.c_str());
}

bool Cmd_UnregisterLog_Execute(COMMAND_ARGS)
{
	result = 0;
	const char* owner = Owner(scriptObj);
	char name[kMaxMessageLength];
	UInt32 selectionOnly = 0, removeFile = 0;
	if (!owner || !s_script->ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 23,
		&selectionOnly, &removeFile))
		return true;

	const bool wildcard = !strcmp(name, "*.*");
	auto it = s_registry.find(owner);
	if (it == s_registry.end())
	{
		if (!wildcard && removeFile)
			DeleteModFile(name);
		return true;
	}

	Logs& logs = it->second;
	if (wildcard)
	{
		if (!selectionOnly)
			logs.names.clear();
		else if (removeFile)
			DeleteModFile(logs.Default());
		logs.selected = kNoDefault;
	}
	else
	{
		UInt32 index = logs.Find(name);
		const std::string target = index != kNoDefault ? logs.names[index] : name;
		if (index != kNoDefault)
		{
			logs.names.erase(logs.names.begin() + index);
			// Removing an earlier entry leaves the stored position unchanged.
			if (index == logs.selected)
				logs.selected = kNoDefault;
		}
		if (removeFile)
			DeleteModFile(target.c_str());
	}
	return true;
}

bool Cmd_GetRegisteredLogNames_Execute(COMMAND_ARGS)
{
	result = 0;
	const char* owner = Owner(scriptObj);
	if (!owner)
		return true;
	const Logs& logs = s_registry[owner];
	auto* list = s_arrays->CreateArray(nullptr, 0, scriptObj);
	if (!list)
		return true;
	for (const auto& name : logs.names)
		s_arrays->AppendElement(list, name.c_str());
	const char* keys[] = { "default log", "log list" };
	const char* selected = logs.Default();
	OBSEArrayElement values[] = { selected ? selected : "", list };
	auto* map = s_arrays->CreateStringMap(keys, values, 2, scriptObj);
	if (map && !s_arrays->AssignCommandResult(map, &result))
		result = 0;
	return true;
}

bool Cmd_Scribe_Execute(COMMAND_ARGS)
{
	const char* owner = Owner(scriptObj);
	char text[kMaxMessageLength];
	UInt32 print = 0;
	if (!owner || !s_script->ExtractFormatStringArgs(0, text, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 22, &print))
		return true;

	const char* message = text;
	char* bar = strrchr(text, '|');
	const char* selector = bar ? bar + 1 : "";
	if (bar == text)
		message = text + strlen(text) - 1;	// v10 keeps the last byte for a single leading bar
	else if (bar)
		*bar = 0;

	const char* name = nullptr;
	if (!*selector)
		name = ResolveName(owner, "*.*", true);
	else if (_stricmp(selector, "Script"))
	{
		name = ResolveName(owner, selector, false);
		if (!name)
			return true;
	}

	const std::string path = name ? ModPath(name) : s_settings.root + kLogs + kScript +
		std::format("{} - [XX]{:06X}.log", owner, scriptObj->GetFormID() & 0x00FFFFFF);
	if (print)
	{
		if (strlen(message) < 512)
			Console_Print("%s", message);
		else
			Console_Print_Long(message);
	}
	if (path.size() < kMaxLogPath)
	{
		std::ofstream file;
		if (OpenOutput(file, path, std::ios::app))
			file << message << std::endl;
	}
	return true;
}

// One attempt even on an empty file, and one extra attempt after a final newline.
// A full buffer must stop the read instead of spinning on a stream with failbit set.
template <typename Visitor>
bool VisitLines(std::ifstream& file, Visitor visit)
{
	char line[kMaxMessageLength];
	UInt32 number = 0;
	while (!file.eof())
	{
		file.getline(line, sizeof(line));
		if (file.bad() || (file.fail() && !file.eof()))
			return false;
		visit(++number, line, file.eof());
	}
	return true;
}

bool Cmd_ReadFromLog_Execute(COMMAND_ARGS)
{
	result = 0;
	const char* owner = Owner(scriptObj);
	char name[kMaxMessageLength];
	if (!owner || !s_script->ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 1))
		return true;
	const char* target = ResolveName(owner, name, true);
	if (!target)
		return true;

	const std::string path = ModPath(target);
	auto* lines = s_arrays->CreateArray(nullptr, 0, scriptObj);
	if (!lines)
		return true;
	s_arrays->AppendElement(lines, path.c_str());
	std::ifstream file(StreamPath(path));
	if (!file)
		s_arrays->AppendElement(lines, "Log file not found");
	else
		VisitLines(file, [lines](UInt32, const char* line, bool eof) {
			if (!eof || *line)
				s_arrays->AppendElement(lines, line);
		});
	if (!s_arrays->AssignCommandResult(lines, &result))
		result = 0;
	return true;
}

bool Cmd_GetLogLineCount_Execute(COMMAND_ARGS)
{
	result = 0;
	const char* owner = Owner(scriptObj);
	char name[kMaxMessageLength];
	if (!owner || !s_script->ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 21))
		return true;
	const char* target = ResolveName(owner, name, false);
	if (target)
	{
		std::ifstream file(StreamPath(ModPath(target)));
		if (file && !VisitLines(file, [&result](UInt32 number, const char*, bool) { result = number; }))
			result = 0;
	}
	return true;
}

bool Cmd_DeleteLinesFromLog_Execute(COMMAND_ARGS)
{
	result = -1;
	const char* owner = Owner(scriptObj);
	char name[kMaxMessageLength];
	UInt32 lower = 1, upper = 0;
	if (!owner || !s_script->ExtractFormatStringArgs(0, name, paramInfo, arg1, opcodeOffset, scriptObj, eventList, 23,
		&lower, &upper) || lower > upper)
		return true;
	result = 0;
	const char* target = ResolveName(owner, name, false);
	if (!target)
		return true;

	const std::string path = ModPath(target);
	const std::string tmp = path + ".tmp";
	std::ifstream file(StreamPath(path));
	std::ofstream output;
	if (!file || !OpenOutput(output, tmp))
		return true;
	bool complete = VisitLines(file, [&](UInt32 number, const char* line, bool) {
		if (number < lower || number > upper)
			output << line << '\n';
	});
	file.close();
	output.close();
	if (complete && output)
		MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
	return true;
}

constexpr UInt32 MakeFourCC(char a, char b, char c, char d)
{
	return (UInt32(a) << 24) | (UInt32(b) << 16) | (UInt32(c) << 8) | UInt32(d);
}

constexpr UInt32 kOwner = MakeFourCC('C', 'S', 'M', 'N');
constexpr UInt32 kName = MakeFourCC('C', 'S', 'R', 'L');
constexpr UInt32 kIndex = MakeFourCC('C', 'S', 'D', 'I');
constexpr UInt32 kEnd = MakeFourCC('C', 'S', 'E', 'C');
constexpr UInt32 kObsolete = MakeFourCC('C', 'S', 'R', 'B');

void SaveGame(void*)
{
	if (!s_settings.persist)
		return;
	const UInt8 end = 0;
	for (const auto& [owner, logs] : s_registry)
	{
		s_serialization->WriteRecord(kOwner, 3, owner.data(), (UInt32)owner.size());
		for (const auto& name : logs.names)
			s_serialization->WriteRecord(kName, 3, name.data(), (UInt32)name.size());
		const UInt32 index = logs.Default() ? logs.selected : kNoDefault;
		s_serialization->WriteRecord(kIndex, 3, &index, sizeof(index));
		s_serialization->WriteRecord(kEnd, 3, &end, sizeof(end));
	}
}

void NewGame(void*)
{
	s_registry.clear();
}

bool ReadText(char (&text)[512], UInt32 length)
{
	if (length >= sizeof(text) || s_serialization->ReadRecordData(text, length) != length)
		return false;
	text[length] = 0;
	return true;
}

void LoadGame(void*)
{
	ConsoleLoad();
	s_registry.clear();
	Logs* logs = nullptr;
	bool inGroup = false;
	UInt32 type, version, length;
	while (s_serialization->GetNextRecordInfo(&type, &version, &length))
	{
		// GetNextRecordInfo skips any unread payload, including obsolete records.
		if (!s_settings.persist)
			continue;
		char text[512];
		if (!inGroup)
		{
			if (type == kObsolete)
				continue;
			if (type != kOwner)
			{
				s_diagnostic << "Unexpected top-level co-save record " << std::hex << type << std::dec << std::endl;
				continue;
			}
			inGroup = true;
			if (ReadText(text, length))
			{
				UInt8 index = GetModIndexByName(text);
				if (index != 0xFF)
					logs = &s_registry[GetNthModName(index)];
			}
		}
		else if (type == kEnd)
		{
			if (logs && logs->selected >= logs->names.size())
				logs->selected = kNoDefault;
			logs = nullptr;
			inGroup = false;
		}
		else if (logs)
		{
			if (type == kName)
			{
				if (ReadText(text, length) && ValidName(text) && !Registered(text))
					logs->names.emplace_back(text);
			}
			else if (type == kIndex && length == sizeof(UInt32))
				s_serialization->ReadRecordData(&logs->selected, sizeof(UInt32));
			else
				s_diagnostic << "Unexpected co-save record " << std::hex << type << std::dec << std::endl;
		}
	}
}

ParamInfo kParams_Scribe[] =
{
	FORMAT_STRING_PARAMS,
	{ "print to console", kParamType_Integer, 1 }
};
ParamInfo kParams_RegisterLog[] =
{
	FORMAT_STRING_PARAMS,
	{ "default flag", kParamType_Integer, 1 }
};
ParamInfo kParams_UnregisterLog[] =
{
	FORMAT_STRING_PARAMS,
	{ "default flag", kParamType_Integer, 1 },
	{ "delete log flag", kParamType_Integer, 1 }
};
ParamInfo kParams_ReadFromLog[] =
{
	{ "format string", kParamType_String, 0 }
};
ParamInfo kParams_DeleteLinesFromLog[] =
{
	FORMAT_STRING_PARAMS,
	{ "lower limit", kParamType_Integer, 0 },
	{ "upper limit", kParamType_Integer, 0 }
};

DEFINE_COMMAND(Scribe, writes a formatted message to a log, 0, 22, kParams_Scribe)
DEFINE_COMMAND(RegisterLog, registers a named log for the calling mod, 0, 22, kParams_RegisterLog)
DEFINE_COMMAND(UnregisterLog, removes a log registration or default, 0, 23, kParams_UnregisterLog)
DEFINE_COMMAND(GetRegisteredLogNames, returns the default and registered log names, 0, 1, kParams_OneOptionalInt)
DEFINE_COMMAND(ReadFromLog, returns the log path and lines, 0, 1, kParams_ReadFromLog)
DEFINE_COMMAND(GetLogLineCount, counts line reads in a named log, 0, 21, kParams_FormatString)
DEFINE_COMMAND(DeleteLinesFromLog, deletes an inclusive range of lines, 0, 23, kParams_DeleteLinesFromLog)

bool ConScribe_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = 2;
	info->name = "ConScribe";
	info->version = 0x0A0181FD;
	const std::string obseIniPath = std::string(obse->GetOblivionDirectory()) + "Data\\OBSE\\obse.ini";
	const bool enabled = GetPrivateProfileIntA("Extensions", "bBuiltinConScribe", 1, obseIniPath.c_str()) != 0;
	if (!enabled || obse->isEditor)
		return enabled;

	s_serialization = static_cast<OBSESerializationInterface*>(obse->QueryInterface(kInterface_Serialization));
	s_arrays = static_cast<OBSEArrayVarInterface*>(obse->QueryInterface(kInterface_ArrayVar));
	s_script = static_cast<OBSEScriptInterface*>(obse->QueryInterface(kInterface_Script));
	return obse->obseVersion >= 20 && obse->oblivionVersion == OBLIVION_VERSION_1_2_416 &&
		s_serialization && s_serialization->version >= 1 && s_arrays && s_script;
}

bool ConScribe_Load(const OBSEInterface* obse)
{
	ReadSettings(std::string(obse->GetOblivionDirectory()) + "Data\\");
	if (!obse->isEditor)
	{
		if (!StartLogging())
			return false;
		auto* strings = static_cast<OBSEStringVarInterface*>(obse->QueryInterface(kInterface_StringVar));
		if (strings)
			strings->Register(strings);
		PluginHandle handle = obse->GetPluginHandle();
		s_serialization->SetSaveCallback(handle, SaveGame);
		s_serialization->SetLoadCallback(handle, LoadGame);
		s_serialization->SetNewGameCallback(handle, NewGame);
	}

	obse->SetOpcodeBase(0x25A0);
	return obse->RegisterCommand(&kCommandInfo_Scribe) &&
		obse->RegisterCommand(&kCommandInfo_RegisterLog) &&
		obse->RegisterCommand(&kCommandInfo_UnregisterLog) &&
		obse->RegisterTypedCommand(&kCommandInfo_GetRegisteredLogNames, kRetnType_Array) &&
		obse->RegisterTypedCommand(&kCommandInfo_ReadFromLog, kRetnType_Array) &&
		obse->RegisterCommand(&kCommandInfo_GetLogLineCount) &&
		obse->RegisterCommand(&kCommandInfo_DeleteLinesFromLog);
}

OBSE_REGISTER_EXTENSION(ConScribe_Query, ConScribe_Load);
}
