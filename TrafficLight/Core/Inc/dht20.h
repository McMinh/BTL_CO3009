#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

void    dht20_init(void);          // gọi 1 lần TRƯỚC scheduler
void    dht20_update(void);        // gọi mỗi 1 s bằng task: đọc kết quả cũ + ra lệnh đo mới
int     dht20_get_temp_x10(void);  // nhiệt độ x10, ví dụ 253 = 25.3 °C
int     dht20_get_humi_x10(void);  // độ ẩm x10, ví dụ 601 = 60.1 %
uint8_t dht20_is_valid(void);      // 1 nếu đã có dữ liệu hợp lệ

#endif
