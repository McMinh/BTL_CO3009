#include "display.h"
#include "global.h"
#include "lcd.h"
#include "dht20.h"
#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>

static const char *mode_name[NUM_MODES] = { "AUTO", "MANUAL", "TUNING" };

// In 1 dòng, tự thêm khoảng trắng cho đủ 16 ký tự (xóa ký tự cũ, không cần lcd_clear)
static void print_line(uint8_t row, const char *s) {
    char buf[LCD_COLS + 1];
    snprintf(buf, sizeof(buf), "%-16s", s);
    lcd_goto(row, 0);
    lcd_print(buf);
}

static char color_char(TL_Color c) {
    switch (c) {
    case RED:   return 'R';
    case GREEN: return 'G';
    case AMBER: return 'Y';
    default:    return '-';
    }
}

// Số giây còn lại của trạng thái hiện tại (làm tròn lên)
static int remain_s(void) {
    return (timer_counter[TIMER_STATE] * SCH_TICK_MS + 999) / 1000;
}

static void env_line(char *buf, int size) {
    if (!dht20_is_valid()) {
        snprintf(buf, size, "DHT20: waiting");
        return;
    }
    int t = dht20_get_temp_x10();
    int h = dht20_get_humi_x10();
    snprintf(buf, size, "T:%s%d.%dC H:%d.%d%%",
             t < 0 ? "-" : "", abs(t) / 10, abs(t) % 10, h / 10, h % 10);
}

void display_update(void) {
    char l1[32], l2[32];
    int t = remain_s();
    int r1 = 0, r2 = 0;

    switch (status) {
    case SAFE_ALL_RED:
        snprintf(l1, sizeof(l1), "SWITCHING...");
        snprintf(l2, sizeof(l2), "-> %s", mode_name[next_mode]);
        break;

    case AUTO_RED1_GREEN2: r2 = t; r1 = t + time_amber; goto show_auto;
    case AUTO_RED1_AMBER2: r1 = r2 = t;                 goto show_auto;
    case AUTO_GREEN1_RED2: r1 = t; r2 = t + time_amber; goto show_auto;
    case AUTO_AMBER1_RED2: r1 = r2 = t;
    show_auto:
        snprintf(l1, sizeof(l1), "AUTO %c1:%d %c2:%d",
                 color_char(traffic_get(1)), r1, color_char(traffic_get(2)), r2);
        env_line(l2, sizeof(l2));
        break;

    case MAN_RED1_GREEN2: case MAN_RED1_AMBER2:
    case MAN_GREEN1_RED2: case MAN_AMBER1_RED2:
        snprintf(l1, sizeof(l1), "MANUAL  BTN2>");
        env_line(l2, sizeof(l2));
        break;

    case TUNE_GREEN:
        snprintf(l1, sizeof(l1), "TUNE GREEN");
        snprintf(l2, sizeof(l2), "Val:%ds (R=%ds)", tune_value, tune_value + time_amber);
        break;

    case TUNE_AMBER:
        snprintf(l1, sizeof(l1), "TUNE AMBER");
        snprintf(l2, sizeof(l2), "Val:%ds (R=%ds)", tune_value, time_green + tune_value);
        break;

    default:
        l1[0] = l2[0] = '\0';
        break;
    }
    print_line(0, l1);
    print_line(1, l2);
}
