#include "fsm_mode.h"
#include "global.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

// Trạng thái an toàn: cả 2 tuyến Đỏ trong 2 s
static void enter_safe(void) {
    status = SAFE_ALL_RED;
    traffic_set(1, RED);          // đặt Đỏ luôn được phép
    traffic_set(2, RED);
    stopTimer(TIMER_BLINK);
    setTimer(TIMER_STATE, SAFE_TIME_MS);
}

static void enter_mode(Mode m) {
    current_mode = m;
    button_clear_flags();         // bỏ các lần nhấn tồn đọng từ chế độ cũ
    switch (m) {
    case MODE_AUTO:   fsm_automatic_enter(); break;
    case MODE_MANUAL: fsm_manual_enter();    break;
    case MODE_TUNING: fsm_tuning_enter();    break;
    default: break;
    }
}

void fsm_init(void) {
    next_mode = MODE_AUTO;
    enter_safe();                 // khởi động: Đỏ cả 2 tuyến rồi vào Tự động
}

void fsm_run(void) {
    // BTN_1 có hiệu lực ở MỌI chế độ, kể cả khi đang ở trạng thái an toàn
    if (isButtonPressed(BTN_MODE)) {
        Mode base = (status == SAFE_ALL_RED) ? next_mode : current_mode;
        next_mode = (Mode)((base + 1) % NUM_MODES);
        enter_safe();
        return;
    }

    switch (status) {
    case SAFE_ALL_RED:
        if (isTimerExpired(TIMER_STATE)) enter_mode(next_mode);
        break;
    case AUTO_RED1_GREEN2: case AUTO_RED1_AMBER2:
    case AUTO_GREEN1_RED2: case AUTO_AMBER1_RED2:
        fsm_automatic_run();
        break;
    case MAN_RED1_GREEN2: case MAN_RED1_AMBER2:
    case MAN_GREEN1_RED2: case MAN_AMBER1_RED2:
        fsm_manual_run();
        break;
    case TUNE_GREEN: case TUNE_AMBER:
        fsm_tuning_run();
        break;
    }
}
