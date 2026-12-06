#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define NUM_TIMERS 10

extern int timer_counter[NUM_TIMERS];
extern int timer_flag[NUM_TIMERS];

void setTimer(int idx, int duration_ms);   // bắt đầu đếm, đơn vị ms
void stopTimer(int idx);                   // hủy timer
int  isTimerExpired(int idx);              // trả 1 nếu hết giờ, đồng thời xóa cờ
void timerRun(void);                       // gọi mỗi tick (10 ms) bằng 1 task của scheduler

#endif
