#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"

typedef enum {
    SAFE_ALL_RED,
    AUTO_RED1_GREEN2, AUTO_RED1_AMBER2, AUTO_GREEN1_RED2, AUTO_AMBER1_RED2,
    MAN_RED1_GREEN2,  MAN_RED1_AMBER2,  MAN_GREEN1_RED2,  MAN_AMBER1_RED2,
    TUNE_GREEN, TUNE_AMBER
} FSM_State;

typedef enum { MODE_AUTO = 0, MODE_MANUAL, MODE_TUNING, NUM_MODES } Mode;

// Software timer
#define TIMER_STATE   0      // đếm thời gian của trạng thái
#define TIMER_BLINK   1      // nhịp nháy khi chỉnh

// Phân công nút
#define BTN_MODE      0      // BTN_1: chuyển chế độ
#define BTN_NEXT      1      // BTN_2: sang pha kế (bằng tay)
#define BTN_INC       1      // BTN_2: tăng (chỉnh)
#define BTN_DEC       2      // BTN_3: giảm (chỉnh)
#define BTN_OK        3      // BTN_4: xác nhận (chỉnh)

// Thời gian và giới hạn (giây)
#define SAFE_TIME_MS  2000
#define GREEN_MIN     1
#define GREEN_MAX     60
#define AMBER_MIN     1
#define AMBER_MAX     9

extern FSM_State status;
extern Mode current_mode;
extern Mode next_mode;
extern int  time_green;
extern int  time_amber;
extern int  tune_value;          // giá trị đang chỉnh (chưa lưu)

#define TIME_RED  (time_green + time_amber)   // Đỏ luôn = Xanh + Vàng

#endif
