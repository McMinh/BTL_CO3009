#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDR  (0x38 << 1)

static int     temp_x10 = 0;
static int     humi_x10 = 0;
static uint8_t valid = 0;
static uint8_t triggered = 0;      // đã ra lệnh đo, đang chờ đọc

static void dht20_trigger(void) {
    uint8_t cmd[3] = { 0xAC, 0x33, 0x00 };
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10) == HAL_OK)
        triggered = 1;
}

void dht20_init(void) {
    HAL_Delay(100);                // datasheet: chờ >= 100 ms sau cấp nguồn
    dht20_trigger();               // ra lệnh đo lần đầu
}

void dht20_update(void) {
    if (triggered) {
        uint8_t d[7];
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, d, 7, 20) == HAL_OK
            && (d[0] & 0x80) == 0) {                     // bit 7 = 0: đo xong
            uint32_t raw_h = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
            uint32_t raw_t = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];

            humi_x10 = (int)((raw_h * 1000) >> 20);          // raw/2^20 * 100 * 10
            temp_x10 = (int)((raw_t * 2000) >> 20) - 500;    // (raw/2^20 * 200 - 50) * 10
            valid = 1;
        }
        triggered = 0;
    }
    dht20_trigger();               // ra lệnh đo cho lần sau
}

int     dht20_get_temp_x10(void) { return temp_x10; }
int     dht20_get_humi_x10(void) { return humi_x10; }
uint8_t dht20_is_valid(void)     { return valid; }
