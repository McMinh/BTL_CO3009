#include "button.h"
#include "main.h"

#define PRESSED_STATE     GPIO_PIN_RESET   // nút active-low (đo ở Bước 3.3)
#define LONG_PRESS_TICKS  100              // 100 x 10 ms = 1 s

static GPIO_TypeDef* const btn_port[NUM_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port, B1_GPIO_Port };
static const uint16_t btn_pin[NUM_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin, B1_Pin };

// 3 lần đọc gần nhất và trạng thái đã ổn định (ban đầu: không nhấn = 1)
static GPIO_PinState reg0[NUM_BUTTONS]   = { 1, 1, 1, 1, 1 };
static GPIO_PinState reg1[NUM_BUTTONS]   = { 1, 1, 1, 1, 1 };
static GPIO_PinState reg2[NUM_BUTTONS]   = { 1, 1, 1, 1, 1 };
static GPIO_PinState stable[NUM_BUTTONS] = { 1, 1, 1, 1, 1 };

static int flag_pressed[NUM_BUTTONS] = {0};
static int flag_long[NUM_BUTTONS]    = {0};
static int hold_counter[NUM_BUTTONS] = {0};

void button_read(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        // Dịch thanh ghi: bỏ lần đọc cũ nhất, thêm lần đọc mới
        reg2[i] = reg1[i];
        reg1[i] = reg0[i];
        reg0[i] = HAL_GPIO_ReadPin(btn_port[i], btn_pin[i]);

        // Chỉ xử lý khi 3 lần đọc giống nhau (đã hết dội)
        if (reg0[i] == reg1[i] && reg1[i] == reg2[i]) {
            if (stable[i] != reg0[i]) {           // trạng thái vừa thay đổi
                stable[i] = reg0[i];
                if (stable[i] == PRESSED_STATE) { // cạnh nhấn xuống
                    flag_pressed[i] = 1;
                    hold_counter[i] = 0;
                }
            }
            // Đếm thời gian giữ để phát hiện nhấn giữ
            if (stable[i] == PRESSED_STATE && hold_counter[i] < LONG_PRESS_TICKS) {
                hold_counter[i]++;
                if (hold_counter[i] == LONG_PRESS_TICKS) flag_long[i] = 1;
            }
        }
    }
}

int isButtonPressed(int i) {
    if (i < 0 || i >= NUM_BUTTONS) return 0;
    if (flag_pressed[i]) { flag_pressed[i] = 0; return 1; }
    return 0;
}

int isButtonLongPressed(int i) {
    if (i < 0 || i >= NUM_BUTTONS) return 0;
    if (flag_long[i]) { flag_long[i] = 0; return 1; }
    return 0;
}

int isButtonHeld(int i) {
    if (i < 0 || i >= NUM_BUTTONS) return 0;
    return stable[i] == PRESSED_STATE;
}

void button_clear_flags(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        flag_pressed[i] = 0;
        flag_long[i] = 0;
    }
}
