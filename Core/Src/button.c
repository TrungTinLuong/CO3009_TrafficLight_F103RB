#include "button.h"
#include "main.h"

#define BUTTON_PRESSED_STATE   GPIO_PIN_RESET
#define BUTTON_RELEASED_STATE  GPIO_PIN_SET
#define LONG_PRESS_TICKS       100  // 100 * 10ms = 1000ms
#define AUTO_REPEAT_TICKS      25   // 25 * 10ms  = 250ms

static GPIO_TypeDef* const btn_ports[NUM_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port
};
static const uint16_t btn_pins[NUM_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin
};

static GPIO_PinState debounce0[NUM_BUTTONS];
static GPIO_PinState debounce1[NUM_BUTTONS];
static GPIO_PinState debounce2[NUM_BUTTONS];
static GPIO_PinState stable_state[NUM_BUTTONS];

static uint8_t pressed_flag[NUM_BUTTONS];
static uint8_t long_pressed_flag[NUM_BUTTONS];
static uint16_t hold_counter[NUM_BUTTONS];

void button_init(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce0[i] = BUTTON_RELEASED_STATE;
        debounce1[i] = BUTTON_RELEASED_STATE;
        debounce2[i] = BUTTON_RELEASED_STATE;
        stable_state[i] = BUTTON_RELEASED_STATE;
        pressed_flag[i] = 0;
        long_pressed_flag[i] = 0;
        hold_counter[i] = 0;
    }
}

void button_reading(void) {
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        debounce2[i] = debounce1[i];
        debounce1[i] = debounce0[i];
        debounce0[i] = HAL_GPIO_ReadPin(btn_ports[i], btn_pins[i]);

        if (debounce0[i] == debounce1[i] && debounce1[i] == debounce2[i]) {
            GPIO_PinState prev = stable_state[i];
            stable_state[i] = debounce0[i];

            if (stable_state[i] == BUTTON_PRESSED_STATE) {
                if (prev == BUTTON_RELEASED_STATE) {
                    // Vua moi nhan xuong -> bat co nhan don
                    pressed_flag[i] = 1;
                    hold_counter[i] = 0;
                } else {
                    // Dang giu -> dem de phat hien nhan giu
                    hold_counter[i]++;
                    if (hold_counter[i] >= LONG_PRESS_TICKS) {
                        long_pressed_flag[i] = 1;
                        hold_counter[i] = LONG_PRESS_TICKS - AUTO_REPEAT_TICKS;
                    }
                }
            } else {
                hold_counter[i] = 0;
                long_pressed_flag[i] = 0;
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (pressed_flag[index]) {
        pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonLongPressed(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    if (long_pressed_flag[index]) {
        long_pressed_flag[index] = 0;
        return 1;
    }
    return 0;
}

uint8_t isButtonHeld(uint8_t index) {
    if (index >= NUM_BUTTONS) return 0;
    return (stable_state[index] == BUTTON_PRESSED_STATE);
}
