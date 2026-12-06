#include "lcd.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR  (0x21 << 1)   // địa chỉ quét được ở Bước 3.4, dịch trái cho HAL
#define LCD_BL    0x08          // P3: đèn nền
#define LCD_EN    0x04          // P2: Enable
#define LCD_RS    0x01          // P0: 0 = lệnh, 1 = dữ liệu

// Gửi 1 nửa byte (4 bit cao) kèm xung EN; chỉ dùng khi khởi tạo
static void lcd_write4(uint8_t nib) {
    uint8_t buf[2] = { nib | LCD_BL | LCD_EN, nib | LCD_BL };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, buf, 2, 10);
}

// Gửi 1 byte = 2 nửa, mỗi nửa 1 xung EN
static void lcd_send(uint8_t val, uint8_t rs) {
    uint8_t hi = val & 0xF0;
    uint8_t lo = (val << 4) & 0xF0;
    uint8_t buf[4] = {
        hi | rs | LCD_BL | LCD_EN, hi | rs | LCD_BL,
        lo | rs | LCD_BL | LCD_EN, lo | rs | LCD_BL
    };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, buf, 4, 10);
}

static void lcd_cmd(uint8_t c)  { lcd_send(c, 0); }
static void lcd_data(uint8_t d) { lcd_send(d, LCD_RS); }

void lcd_init(void) {
    HAL_Delay(50);              // chờ LCD ổn định sau cấp nguồn
    lcd_write4(0x30); HAL_Delay(5);
    lcd_write4(0x30); HAL_Delay(1);
    lcd_write4(0x30); HAL_Delay(1);
    lcd_write4(0x20); HAL_Delay(1);   // chuyển sang chế độ 4 bit
    lcd_cmd(0x28);              // 4 bit, 2 dòng, font 5x8
    lcd_cmd(0x08);              // tắt hiển thị
    lcd_cmd(0x01); HAL_Delay(2);// xóa màn hình (lệnh chậm, chỉ dùng lúc init)
    lcd_cmd(0x06);              // con trỏ tự tăng
    lcd_cmd(0x0C);              // bật hiển thị, ẩn con trỏ
}

void lcd_goto(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0 ? 0x00 : 0x40) + col;
    lcd_cmd(0x80 | addr);
}

void lcd_print(const char *s) {
    while (*s) lcd_data((uint8_t)*s++);
}

void lcd_print_int(int n) {
    char buf[12];
    int i = 0;
    if (n == 0) { lcd_data('0'); return; }
    if (n < 0)  { lcd_data('-'); n = -n; }
    while (n > 0) { buf[i++] = '0' + n % 10; n /= 10; }
    while (i > 0) lcd_data(buf[--i]);      // in ngược lại cho đúng thứ tự
}

void lcd_clear(void) {
    for (uint8_t r = 0; r < LCD_ROWS; r++) {
        lcd_goto(r, 0);
        for (uint8_t c = 0; c < LCD_COLS; c++) lcd_data(' ');
    }
    lcd_goto(0, 0);
}
