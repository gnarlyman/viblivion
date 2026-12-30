#include "OBSE/obse_prefix.h"
#include "OBSE/ThreadLocal.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/Loops.h"

extern DWORD g_mainThreadID;

namespace
{
	struct TlsHolder
	{
		ThreadLocalData* data = NULL;

		~TlsHolder()
		{
			// Free per-thread singletons when worker threads exit while the engine heap is alive.
			// Skip teardown on the main thread at process exit after WinMain has torn down g_formHeap.
			if (data && g_mainThreadID && GetCurrentThreadId() != g_mainThreadID)
			{
				delete data->userFunctionManager;
				delete data->loopManager;
				delete data;
				data = NULL;
			}
		}
	};

	thread_local TlsHolder s_tlsHolder;
}

ThreadLocalData& ThreadLocalData::Get()
{
	if (!s_tlsHolder.data)
		s_tlsHolder.data = new ThreadLocalData();
	return *s_tlsHolder.data;
}

ThreadLocalData* ThreadLocalData::TryGet()
{
	return s_tlsHolder.data;
}

void ThreadLocalData::Init()
{
}

void ThreadLocalData::DeInit()
{
}
