#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"

static void enter_auto_phase(SystemState next_state,
                             TrafficColor c1, TrafficColor c2,
                             uint8_t cd1, uint8_t cd2,
                             uint8_t phase_sec) {
    status = next_state;
    road1_color = c1;
    road2_color = c2;
    countdown_1 = cd1;
    countdown_2 = cd2;
    traffic_set(1, c1);
    traffic_set(2, c2);
    setTimer(0, (uint32_t)phase_sec * 1000U);
    setTimer(2, 1000U);
}

static void clear_unused_buttons(void) {
    (void)isButtonPressed(1);
    (void)isButtonPressed(2);
    (void)isButtonPressed(3);
}

void fsm_automatic_run(void) {
    switch (status) {
        case AUTO_INIT:
            clear_unused_buttons();
            enter_auto_phase(AUTO_RED1_GREEN2, TL_RED, TL_GREEN,
                             time_red, time_green, time_green);
            break;

        case AUTO_RED1_GREEN2:
            clear_unused_buttons();
            if (isTimerExpired(0)) {
                enter_auto_phase(AUTO_RED1_AMBER2, TL_RED, TL_AMBER,
                                 time_amber, time_amber, time_amber);
            } else if (isTimerExpired(2)) {
                if (countdown_1 > 1) countdown_1--;
                if (countdown_2 > 1) countdown_2--;
                setTimer(2, 1000U);
            }
            if (isButtonPressed(0)) {
                man_target_state = MAN_RED1_GREEN2;
                status = MAN_INIT;
            }
            break;

        case AUTO_RED1_AMBER2:
            clear_unused_buttons();
            if (isTimerExpired(0)) {
                enter_auto_phase(AUTO_GREEN1_RED2, TL_GREEN, TL_RED,
                                 time_green, time_red, time_green);
            } else if (isTimerExpired(2)) {
                if (countdown_1 > 1) countdown_1--;
                if (countdown_2 > 1) countdown_2--;
                setTimer(2, 1000U);
            }
            if (isButtonPressed(0)) {
                man_target_state = MAN_RED1_AMBER2;
                status = MAN_INIT;
            }
            break;

        case AUTO_GREEN1_RED2:
            clear_unused_buttons();
            if (isTimerExpired(0)) {
                enter_auto_phase(AUTO_AMBER1_RED2, TL_AMBER, TL_RED,
                                 time_amber, time_amber, time_amber);
            } else if (isTimerExpired(2)) {
                if (countdown_1 > 1) countdown_1--;
                if (countdown_2 > 1) countdown_2--;
                setTimer(2, 1000U);
            }
            if (isButtonPressed(0)) {
                man_target_state = MAN_GREEN1_RED2;
                status = MAN_INIT;
            }
            break;

        case AUTO_AMBER1_RED2:
            clear_unused_buttons();
            if (isTimerExpired(0)) {
                enter_auto_phase(AUTO_RED1_GREEN2, TL_RED, TL_GREEN,
                                 time_red, time_green, time_green);
            } else if (isTimerExpired(2)) {
                if (countdown_1 > 1) countdown_1--;
                if (countdown_2 > 1) countdown_2--;
                setTimer(2, 1000U);
            }
            if (isButtonPressed(0)) {
                man_target_state = MAN_AMBER1_RED2;
                status = MAN_INIT;
            }
            break;

        default:
            break;
    }
}
