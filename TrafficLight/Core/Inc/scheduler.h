#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS  10
#define SCH_TICK_MS    10      // 1 tick = 10 ms (TIM2)

typedef struct {
    void     (*pTask)(void);   // con trỏ tới hàm task
    uint32_t Delay;            // số tick còn lại (tương đối so với task trước)
    uint32_t Period;           // chu kỳ (tick), 0 = one-shot
    uint8_t  RunMe;            // cờ báo task sẵn sàng chạy
    uint32_t TaskID;
} sTask;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);          // gọi trong ngắt timer
void     SCH_Dispatch_Tasks(void);  // gọi trong while(1)

#endif
