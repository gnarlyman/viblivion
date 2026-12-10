#include "OBSE/obse_prefix.h"
// Main-loop tasks for plugins (OBSETasksInterface, OBSETasks2Interface in PluginAPI.h).
#pragma once

#include "OBSE/PluginAPI.h"

template<typename T>
class Task
{
public:
	explicit Task(TaskFunc<T> apFunc) : m_pFunc(apFunc) {}
	T Run() { return m_pFunc(); }

private:
	TaskFunc<T> m_pFunc;
};

namespace TaskManager
{
	// OBSEHooks::OnFrame: runs every queued task once.
	void Run();

	extern const OBSETasksInterface		g_kTasksInterface;
	extern const OBSETasks2Interface	g_kTasks2Interface;
}
