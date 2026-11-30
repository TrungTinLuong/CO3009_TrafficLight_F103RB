#include "traffic_light.h"
#include "main.h"

static void set_pins(GPIO_TypeDef* portA, uint16_t pinA,
                     GPIO_TypeDef* portB, uint16_t pinB,
                     TrafficColor color) {
    GPIO_PinState a = GPIO_PIN_RESET;
    GPIO_PinState b = GPIO_PIN_RESET;

    switch (color) {
        case TL_OFF:
            a = GPIO_PIN_RESET; b = GPIO_PIN_RESET; // (0, 0)
            break;
        case TL_AMBER:
            a = GPIO_PIN_RESET; b = GPIO_PIN_SET;   // (0, 1)
            break;
        case TL_GREEN:
            a = GPIO_PIN_SET;   b = GPIO_PIN_RESET; // (1, 0)
            break;
        case TL_RED:
            a = GPIO_PIN_SET;   b = GPIO_PIN_SET;   // (1, 1)
            break;
        default:
            a = GPIO_PIN_RESET; b = GPIO_PIN_RESET;
            break;
    }

    HAL_GPIO_WritePin(portA, pinA, a);
    HAL_GPIO_WritePin(portB, pinB, b);
}

void traffic_init(void) {
    traffic_off_all();
}

void traffic_set(uint8_t road, TrafficColor color) {
    if (road == 1) {
        set_pins(TL1_A_GPIO_Port, TL1_A_Pin, TL1_B_GPIO_Port, TL1_B_Pin, color);
    } else if (road == 2) {
        set_pins(TL2_A_GPIO_Port, TL2_A_Pin, TL2_B_GPIO_Port, TL2_B_Pin, color);
    }
}

void traffic_off_all(void) {
    traffic_set(1, TL_OFF);
    traffic_set(2, TL_OFF);
}
