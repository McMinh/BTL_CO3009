#include "software_timer.h"
#include "scheduler.h"     // lấy SCH_TICK_MS

int timer_counter[NUM_TIMERS] = {0};
int timer_flag[NUM_TIMERS]    = {0};

void setTimer(int idx, int duration_ms) {
    if (idx < 0 || idx >= NUM_TIMERS) return;
    timer_counter[idx] = duration_ms / SCH_TICK_MS;   // đổi ms -> số tick
    timer_flag[idx] = 0;
    if (timer_counter[idx] == 0) timer_flag[idx] = 1; // thời gian < 1 tick: hết giờ luôn
}

void stopTimer(int idx) {
    if (idx < 0 || idx >= NUM_TIMERS) return;
    timer_counter[idx] = 0;
    timer_flag[idx] = 0;
}

int isTimerExpired(int idx) {
    if (idx < 0 || idx >= NUM_TIMERS) return 0;
    if (timer_flag[idx]) {
        timer_flag[idx] = 0;
        return 1;
    }
    return 0;
}

void timerRun(void) {
    for (int i = 0; i < NUM_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) timer_flag[i] = 1;
        }
    }
}
