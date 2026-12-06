#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_COLS 16
#define LCD_ROWS 2

void lcd_init(void);                       // gọi 1 lần TRƯỚC khi chạy scheduler
void lcd_clear(void);                      // xóa bằng khoảng trắng (không cần delay)
void lcd_goto(uint8_t row, uint8_t col);   // row 0..1, col 0..15
void lcd_print(const char *s);
void lcd_print_int(int n);

#endif
