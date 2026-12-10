#include "OBSE/obse_prefix.h"
// Main-loop tasks: two queues (tasks that run until removed, and removable tasks that leave when they return true),
// run in queue order once a frame. Handles are never freed, so a removed task can be queued again.
#include "OBSE/Tasks.h"

namespace
{
	template<typename T>
	struct TaskQueue
	{
		std::vector<Task<T>*>	kTasks;
		bool					bRunning = false;
		bool					bRemovedWhileRunning = false;

		void Enqueue(Task<T>* apTask)
		{
			if (apTask && !IsPresent(apTask))
				kTasks.push_back(apTask);
		}

		bool IsPresent(Task<T>* apTask) const
		{
			return apTask && std::find(kTasks.begin(), kTasks.end(), apTask) != kTasks.end();
		}

		// While the queue runs, a removed task's slot is cleared and compacted after the run.
		void Remove(Task<T>* apTask)
		{
			auto it = std::find(kTasks.begin(), kTasks.end(), apTask);
			if (!apTask || it == kTasks.end())
				return;
			if (bRunning)
			{
				*it = nullptr;
				bRemovedWhileRunning = true;
			}
			else
				kTasks.erase(it);
		}

		void Compact()
		{
			if (bRemovedWhileRunning)
				kTasks.erase(std::remove(kTasks.begin(), kTasks.end(), nullptr), kTasks.end());
			bRemovedWhileRunning = false;
		}
	};

	TaskQueue<void> s_kTasks;
	TaskQueue<bool> s_kRemovableTasks;

	Task<void>* EnqueueTask(TaskFunc<void> apFunc)
	{
		if (!apFunc)
			return nullptr;
		Task<void>* pTask = new Task<void>(apFunc);
		s_kTasks.Enqueue(pTask);
		return pTask;
	}

	void RemoveTask(Task<void>* apTask) { s_kTasks.Remove(apTask); }
	bool IsTaskPresent(Task<void>* apTask) { return s_kTasks.IsPresent(apTask); }
	void ReEnqueueTask(Task<void>* apTask) { s_kTasks.Enqueue(apTask); }

	Task<bool>* EnqueueTaskRemovable(TaskFunc<bool> apFunc)
	{
		if (!apFunc)
			return nullptr;
		Task<bool>* pTask = new Task<bool>(apFunc);
		s_kRemovableTasks.Enqueue(pTask);
		return pTask;
	}

	void RemoveTaskRemovable(Task<bool>* apTask) { s_kRemovableTasks.Remove(apTask); }
	bool IsTaskPresentRemovable(Task<bool>* apTask) { return s_kRemovableTasks.IsPresent(apTask); }
	void ReEnqueueTaskRemovable(Task<bool>* apTask) { s_kRemovableTasks.Enqueue(apTask); }

	bool HasTasks() { return !s_kTasks.kTasks.empty() || !s_kRemovableTasks.kTasks.empty(); }
}

namespace TaskManager
{
	const OBSETasksInterface g_kTasksInterface =
	{
		EnqueueTask,
		RemoveTask,
		IsTaskPresent,
	};

	const OBSETasks2Interface g_kTasks2Interface =
	{
		OBSETasks2Interface::kVersion,
		EnqueueTask,
		RemoveTask,
		IsTaskPresent,
		ReEnqueueTask,
		EnqueueTaskRemovable,
		RemoveTaskRemovable,
		IsTaskPresentRemovable,
		ReEnqueueTaskRemovable,
		HasTasks,
	};

	void Run()
	{
		// Only the tasks queued before the run: one queued by a task starts next frame.
		s_kTasks.bRunning = true;
		for (size_t i = 0, uiCount = s_kTasks.kTasks.size(); i < uiCount; ++i)
			if (Task<void>* pTask = s_kTasks.kTasks[i])
				pTask->Run();
		s_kTasks.bRunning = false;
		s_kTasks.Compact();

		s_kRemovableTasks.bRunning = true;
		for (size_t i = 0, uiCount = s_kRemovableTasks.kTasks.size(); i < uiCount; ++i)
		{
			Task<bool>* pTask = s_kRemovableTasks.kTasks[i];
			if (pTask && pTask->Run())
				s_kRemovableTasks.Remove(pTask);
		}
		s_kRemovableTasks.bRunning = false;
		s_kRemovableTasks.Compact();
	}
}
