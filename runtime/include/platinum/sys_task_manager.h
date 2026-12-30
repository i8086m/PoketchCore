#pragma once

typedef struct SysTask SysTask;
typedef struct SysTaskManager SysTaskManager;

typedef void (*SysTaskFunc)(SysTask *, void *);

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct SysTask {
    SysTaskManager *manager;
    SysTask *prevTask;
    SysTask *nextTask;
    uint32_t priority;
    void *param;
    SysTaskFunc callback;
    enum TaskState state;
} SysTask;

typedef struct SysTaskManager {
    uint16_t maxTasks;
    uint16_t stackPointer;
    SysTask sentinelTask;
    SysTask **taskStack;
    SysTask *tasks;
    BOOL locked; // The task manager can't execute while a task is being added
    SysTask *currentTask; // The task that is currently being executed
    SysTask *nextTask; // The task that will be executed next
} SysTaskManager;

uint32_t SysTaskManager_GetRequiredSize(uint32_t maxTasks);

SysTaskManager *SysTaskManager_Init(uint32_t maxTasks, void *memory);

void SysTaskManager_InternalInit(SysTaskManager *sysTaskMgr);

void SysTaskManager_ExecuteTasks(SysTaskManager *sysTaskMgr);

SysTask *SysTaskManager_AddTask(SysTaskManager *sysTaskMgr, SysTaskFunc callback, void *param, uint32_t priority);

void SysTask_Delete(SysTask *task);

void SysTask_SetCallback(SysTask *task, SysTaskFunc callback);

void *SysTask_GetParam(SysTask *task);

uint32_t SysTask_GetPriority(SysTask *task);
