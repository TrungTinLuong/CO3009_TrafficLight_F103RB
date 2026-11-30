#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>

#define NUM_BUTTONS 4

void button_init(void);
void button_reading(void);                     // Goi moi 10ms boi Scheduler
uint8_t isButtonPressed(uint8_t index);        // Nhan don (tu xoa co sau khi doc)
uint8_t isButtonLongPressed(uint8_t index);    // Nhan giu >= 1s (lap lai moi 250ms)
uint8_t isButtonHeld(uint8_t index);           // Dang giu nut lien tuc

#endif /* INC_BUTTONS_H_ */
