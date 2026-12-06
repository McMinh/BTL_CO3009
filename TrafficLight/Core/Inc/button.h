#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#define NUM_BUTTONS  5
#define BTN_USER     4          // chỉ số của nút USER (PC13)

void button_read(void);             // gọi mỗi 10 ms bằng task của scheduler
int  isButtonPressed(int i);        // 1 lần cho mỗi lần nhấn (tự xóa cờ)
int  isButtonLongPressed(int i);    // 1 lần khi giữ đủ 1 s (tự xóa cờ)
int  isButtonHeld(int i);           // 1 nếu đang giữ
void button_clear_flags(void);      // xóa các lần nhấn còn tồn đọng

#endif
