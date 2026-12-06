#include "scheduler.h"
#include "main.h"     // để dùng __disable_irq / __enable_irq

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t  SCH_count = 0;
static uint32_t SCH_next_id = 1;

void SCH_Init(void) {
    SCH_count = 0;
    SCH_next_id = 1;
}

/* Chèn task t vào đúng vị trí theo Delay tương đối.
   Gọi khi đã tắt ngắt. Trả về 1 nếu thành công. */
static uint8_t SCH_Insert(sTask t) {
    if (SCH_count >= SCH_MAX_TASKS) return 0;

    // 1. Tìm vị trí: trừ dần Delay của các task đứng trước
    uint8_t i = 0;
    while (i < SCH_count && SCH_tasks_G[i].Delay <= t.Delay) {
        t.Delay -= SCH_tasks_G[i].Delay;
        i++;
    }
    // 2. Dịch các task từ vị trí i sang phải 1 ô
    for (uint8_t j = SCH_count; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }
    // 3. Task ngay phía sau bị trừ Delay của task mới
    if (i < SCH_count) {
        SCH_tasks_G[i + 1].Delay -= t.Delay;
    }
    t.RunMe = (i == 0 && t.Delay == 0);   // chèn vào đầu với Delay 0 -> chạy ngay
    SCH_tasks_G[i] = t;
    SCH_count++;
    return 1;
}

/* Xóa task tại vị trí i. Gọi khi đã tắt ngắt. */
static void SCH_Remove_At(uint8_t i) {
    // Delay của task bị xóa cộng dồn cho task phía sau để giữ đúng thời điểm
    if (i + 1 < SCH_count) {
        SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;
    }
    for (uint8_t j = i; j < SCH_count - 1; j++) {
        SCH_tasks_G[j] = SCH_tasks_G[j + 1];
    }
    SCH_count--;
    // Task mới lên đầu có Delay 0 = chạy cùng lúc với task vừa xóa
    if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    sTask t = { pFunc, DELAY, PERIOD, 0, 0 };
    uint32_t id = 0;

    __disable_irq();
    t.TaskID = SCH_next_id;
    if (SCH_Insert(t)) id = SCH_next_id++;
    __enable_irq();

    return id;     // 0 = thất bại (danh sách đầy)
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    uint8_t found = 0;
    __disable_irq();
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            SCH_Remove_At(i);
            found = 1;
            break;
        }
    }
    __enable_irq();
    return found;
}

/* O(1): chỉ xử lý task đầu danh sách */
void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
    while (1) {
        __disable_irq();
        if (SCH_count == 0 || SCH_tasks_G[0].RunMe == 0) {
            __enable_irq();
            break;                       // không còn task đến hạn
        }
        sTask t = SCH_tasks_G[0];
        SCH_Remove_At(0);                // xóa khỏi đầu danh sách
        if (t.Period > 0) {              // task định kỳ -> thêm lại, giữ nguyên ID
            t.Delay = t.Period;
            SCH_Insert(t);
        }
        __enable_irq();

        t.pTask();                       // chạy task (ngoài vùng tắt ngắt)
    }
}
