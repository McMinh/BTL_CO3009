#include "fsm_tuning.h"
#include "global.h"

#define BLINK_MS  250            // đảo mỗi 250 ms -> nháy 2 Hz

static uint8_t blink_on = 0;

// Màu đang chỉnh
static TL_Color tune_color(void) {
    return (status == TUNE_GREEN) ? GREEN : AMBER;
}

// Vào một mục chỉnh: nạp giá trị hiện tại vào biến tạm, bắt đầu nháy
static void go(FSM_State s) {
    status = s;
    tune_value = (s == TUNE_GREEN) ? time_green : time_amber;

    traffic_set(2, RED);         // tuyến 2 luôn Đỏ -> tuyến 1 Xanh vẫn an toàn
    blink_on = 1;
    traffic_set(1, tune_color());
    setTimer(TIMER_BLINK, BLINK_MS);
}

// Tăng/giảm có quay vòng trong [min, max] -> không bao giờ ra giá trị sai
static int wrap(int v, int min, int max) {
    if (v > max) return min;
    if (v < min) return max;
    return v;
}

void fsm_tuning_enter(void) {
    go(TUNE_GREEN);
}

void fsm_tuning_run(void) {
    int min = (status == TUNE_GREEN) ? GREEN_MIN : AMBER_MIN;
    int max = (status == TUNE_GREEN) ? GREEN_MAX : AMBER_MAX;

    // 1. Nháy đèn 1
    if (isTimerExpired(TIMER_BLINK)) {
        blink_on = !blink_on;
        traffic_set(1, blink_on ? tune_color() : OFF);
        setTimer(TIMER_BLINK, BLINK_MS);
    }

    // 2. Tăng / giảm (chỉ sửa biến tạm, CHƯA lưu)
    if (isButtonPressed(BTN_INC)) tune_value = wrap(tune_value + 1, min, max);
    if (isButtonPressed(BTN_DEC)) tune_value = wrap(tune_value - 1, min, max);

    // 3. Xác nhận: lưu rồi chuyển sang mục kia
    if (isButtonPressed(BTN_OK)) {
        if (status == TUNE_GREEN) {
            time_green = tune_value;
            go(TUNE_AMBER);
        } else {
            time_amber = tune_value;
            go(TUNE_GREEN);
        }
    }
}
