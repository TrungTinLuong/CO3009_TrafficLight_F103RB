#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS 40
#define NO_TASK_ID    0

typedef struct {
    void (*pTask)(void);    // Con tro toi ham task
    uint32_t Delay;         // So tick con lai (tuong doi so voi task truoc)
    uint32_t Period;        // Chu ky (ticks), 0 = one-shot task
    uint8_t RunMe;          // Co bao task san sang chay
    uint32_t TaskID;        // ID duy nhat cua task
} sTask;

void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void);          // O(1) - goi trong ngat timer 10ms
void SCH_Dispatch_Tasks(void);  // Goi trong while(1)

#endif /* INC_SCHEDULER_H_ */
