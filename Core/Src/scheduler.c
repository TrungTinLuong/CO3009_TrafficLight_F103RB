#include "scheduler.h"
#include "main.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t next_task_id = 1;

static uint32_t SCH_Generate_ID(void) {
    uint32_t id = next_task_id++;
    if (next_task_id == NO_TASK_ID) {
        next_task_id = 1;
    }
    return id;
}

static uint32_t SCH_Insert_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD, uint32_t taskID) {
    if (pFunc == NULL || SCH_count >= SCH_MAX_TASKS) {
        return NO_TASK_ID;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t pos = 0;
    while (pos < SCH_count && DELAY >= SCH_tasks_G[pos].Delay) {
        DELAY -= SCH_tasks_G[pos].Delay;
        pos++;
    }

    for (uint32_t i = SCH_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    if (pos < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= DELAY;
    }

    SCH_tasks_G[pos].pTask = pFunc;
    SCH_tasks_G[pos].Delay = DELAY;
    SCH_tasks_G[pos].Period = PERIOD;
    SCH_tasks_G[pos].RunMe = 0;
    SCH_tasks_G[pos].TaskID = taskID;
    SCH_count++;

    if (!primask) {
        __enable_irq();
    }
    return taskID;
}

void SCH_Init(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = NULL;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }
    SCH_count = 0;
    next_task_id = 1;

    if (!primask) {
        __enable_irq();
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunc == NULL || SCH_count >= SCH_MAX_TASKS) {
        return NO_TASK_ID;
    }
    uint32_t id = SCH_Generate_ID();
    return SCH_Insert_Task(pFunc, DELAY, PERIOD, id);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID || SCH_count == 0) {
        return 0;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    uint32_t pos = SCH_count;
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            pos = i;
            break;
        }
    }

    if (pos == SCH_count) {
        if (!primask) {
            __enable_irq();
        }
        return 0;
    }

    uint8_t deleted_due = (pos == 0 && SCH_tasks_G[0].RunMe > 0);

    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay += SCH_tasks_G[pos].Delay;
    }

    for (uint32_t i = pos; i + 1 < SCH_count; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;
    SCH_tasks_G[SCH_count].pTask = NULL;
    SCH_tasks_G[SCH_count].Delay = 0;
    SCH_tasks_G[SCH_count].Period = 0;
    SCH_tasks_G[SCH_count].RunMe = 0;
    SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

    if (deleted_due && SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }

    if (!primask) {
        __enable_irq();
    }
    return 1;
}

void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
    while (1) {
        uint32_t primask = __get_PRIMASK();
        __disable_irq();

        if (SCH_count == 0 || SCH_tasks_G[0].RunMe == 0) {
            if (!primask) {
                __enable_irq();
            }
            break;
        }

        sTask current = SCH_tasks_G[0];

        for (uint32_t i = 0; i + 1 < SCH_count; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask = NULL;
        SCH_tasks_G[SCH_count].Delay = 0;
        SCH_tasks_G[SCH_count].Period = 0;
        SCH_tasks_G[SCH_count].RunMe = 0;
        SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        if (current.Period > 0) {
            SCH_Insert_Task(current.pTask, current.Period, current.Period, current.TaskID);
        }

        if (!primask) {
            __enable_irq();
        }

        if (current.pTask != NULL) {
            (*current.pTask)();
        }
    }
}
