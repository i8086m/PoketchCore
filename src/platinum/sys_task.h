#pragma once

#include "platinum/sys_task_manager.h"

// Note: Tasks are executed in order of priority, from lowest to highest.
SysTask *SysTask_Start(SysTaskFunc callback, void *param, uint32_t priority);

SysTask *SysTask_ExecuteOnVBlank(SysTaskFunc callback, void *param, uint32_t priority);

SysTask *SysTask_CreateOnPrintQueue(SysTaskFunc callback, void *param, uint32_t priority);

SysTask *SysTask_ExecuteAfterVBlank(SysTaskFunc callback, void *param, uint32_t priority);

void SysTask_Done(SysTask *task);
