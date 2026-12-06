#include "fsm_automatic.h"
#include "global.h"

// Vào một pha: đặt đèn + bắt đầu đếm thời gian
static void go(FSM_State s) {
    switch (s) {
    case AUTO_RED1_GREEN2: traffic_set_both(RED, GREEN);  setTimer(TIMER_STATE, time_green * 1000); break;
    case AUTO_RED1_AMBER2: traffic_set_both(RED, AMBER);  setTimer(TIMER_STATE, time_amber * 1000); break;
    case AUTO_GREEN1_RED2: traffic_set_both(GREEN, RED);  setTimer(TIMER_STATE, time_green * 1000); break;
    case AUTO_AMBER1_RED2: traffic_set_both(AMBER, RED);  setTimer(TIMER_STATE, time_amber * 1000); break;
    default: return;
    }
    status = s;
}

void fsm_automatic_enter(void) {
    go(AUTO_RED1_GREEN2);
}

void fsm_automatic_run(void) {
    if (!isTimerExpired(TIMER_STATE)) return;     // chưa hết giờ -> không làm gì
    switch (status) {
    case AUTO_RED1_GREEN2: go(AUTO_RED1_AMBER2); break;
    case AUTO_RED1_AMBER2: go(AUTO_GREEN1_RED2); break;
    case AUTO_GREEN1_RED2: go(AUTO_AMBER1_RED2); break;
    case AUTO_AMBER1_RED2: go(AUTO_RED1_GREEN2); break;
    default: break;
    }
}
