#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

// Giá trị enum = mã 2 bit (A,B) đã đo ở Bước 3.2
typedef enum {
    OFF   = 0,   // (0,0)
    AMBER = 1,   // (0,1)
    GREEN = 2,   // (1,0)
    RED   = 3    // (1,1)
} TL_Color;

void     traffic_init(void);                     // tắt cả 2 tuyến
uint8_t  traffic_set(uint8_t way, TL_Color c);   // way = 1 hoặc 2; trả về 1 nếu thành công
TL_Color traffic_get(uint8_t way);               // màu hiện tại của tuyến

void traffic_set_both(TL_Color c1, TL_Color c2);   // đặt 2 tuyến theo thứ tự an toàn

#endif
