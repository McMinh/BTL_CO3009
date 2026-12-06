#include "traffic_light.h"
#include "main.h"

// Bảng tra chân: phần tử [0] là tuyến 1, [1] là tuyến 2
static GPIO_TypeDef* const portA[2] = { TL1_A_GPIO_Port, TL2_A_GPIO_Port };
static const uint16_t      pinA[2]  = { TL1_A_Pin,       TL2_A_Pin       };
static GPIO_TypeDef* const portB[2] = { TL1_B_GPIO_Port, TL2_B_GPIO_Port };
static const uint16_t      pinB[2]  = { TL1_B_Pin,       TL2_B_Pin       };

static TL_Color current[2] = { OFF, OFF };

void traffic_init(void) {
    traffic_set(1, OFF);
    traffic_set(2, OFF);
}

uint8_t traffic_set(uint8_t way, TL_Color c) {
    if (way < 1 || way > 2) return 0;
    uint8_t i = way - 1;        // chỉ số tuyến này
    uint8_t other = 1 - i;      // chỉ số tuyến kia

    // An toàn: không cho 2 tuyến cùng Xanh
    if (c == GREEN && current[other] == GREEN) return 0;

    HAL_GPIO_WritePin(portA[i], pinA[i], (GPIO_PinState)((c >> 1) & 1));  // bit cao -> A
    HAL_GPIO_WritePin(portB[i], pinB[i], (GPIO_PinState)(c & 1));         // bit thấp -> B
    current[i] = c;
    return 1;
}

TL_Color traffic_get(uint8_t way) {
    if (way < 1 || way > 2) return OFF;
    return current[way - 1];
}

// Luôn đặt tuyến KHÔNG xanh trước, tuyến xanh sau,
// để không bị lớp bảo vệ chặn khi đổi pha (ví dụ R1-Y2 -> G1-R2)
void traffic_set_both(TL_Color c1, TL_Color c2) {
    if (c1 == GREEN) {
        traffic_set(2, c2);
        traffic_set(1, c1);
    } else {
        traffic_set(1, c1);
        traffic_set(2, c2);
    }
}
