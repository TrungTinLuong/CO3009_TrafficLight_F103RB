#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>
#include "traffic_light.h"

typedef enum {
    SYS_SPLASH = 0,

    AUTO_INIT,
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2,

    MAN_INIT,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2,
    MAN_ALL_AMBER,
    MAN_ALL_RED,

    TUNE_INIT,
    TUNE_RED,
    TUNE_AMBER,
    TUNE_GREEN,
    TUNE_SAVED_DELAY
} SystemState;

typedef enum {
    TUNE_MSG_NONE = 0,
    TUNE_MSG_ERR,
    TUNE_MSG_SAVED
} TuneMessageType;

extern SystemState status;
extern SystemState man_target_state;

extern uint8_t time_red;
extern uint8_t time_amber;
extern uint8_t time_green;

extern uint8_t temp_red;
extern uint8_t temp_amber;
extern uint8_t temp_green;

extern TrafficColor road1_color;
extern TrafficColor road2_color;
extern uint8_t countdown_1;
extern uint8_t countdown_2;

extern uint8_t tune_blink_on;
extern TuneMessageType tune_msg_type;

void global_init(void);
void lcd_update_task(void);

#endif /* INC_GLOBAL_H_ */
