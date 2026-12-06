#include "fsm_manual.h"
#include "global.h"

static void go(FSM_State s) {
    switch (s) {
    case MAN_RED1_GREEN2: traffic_set_both(RED, GREEN); break;
    case MAN_RED1_AMBER2: traffic_set_both(RED, AMBER); break;
    case MAN_GREEN1_RED2: traffic_set_both(GREEN, RED); break;
    case MAN_AMBER1_RED2: traffic_set_both(AMBER, RED); break;
    default: return;
    }
    status = s;
}

void fsm_manual_enter(void) {
    stopTimer(TIMER_STATE);       // bằng tay: không đếm giờ
    go(MAN_RED1_GREEN2);
}

void fsm_manual_run(void) {
    if (!isButtonPressed(BTN_NEXT)) return;
    switch (status) {             // luôn đi qua Vàng, không nhảy thẳng Xanh -> Đỏ
    case MAN_RED1_GREEN2: go(MAN_RED1_AMBER2); break;
    case MAN_RED1_AMBER2: go(MAN_GREEN1_RED2); break;
    case MAN_GREEN1_RED2: go(MAN_AMBER1_RED2); break;
    case MAN_AMBER1_RED2: go(MAN_RED1_GREEN2); break;
    default: break;
    }
}
