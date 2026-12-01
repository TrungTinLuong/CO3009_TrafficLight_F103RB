#include "fsm_manual.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"

static uint8_t man_blink_on = 1;

static void enter_manual_phase(SystemState next_state, TrafficColor c1, TrafficColor c2) {
    status = next_state;
    road1_color = c1;
    road2_color = c2;
    traffic_set(1, c1);
    traffic_set(2, c2);
}

static void handle_common_manual_buttons(SystemState next_phase, TrafficColor nc1, TrafficColor nc2) {
    if (isButtonPressed(0)) {
        status = TUNE_INIT;
        return;
    }
    if (isButtonPressed(1)) {
        enter_manual_phase(next_phase, nc1, nc2);
        return;
    }
    if (isButtonPressed(2)) {
        status = MAN_ALL_AMBER;
        man_blink_on = 1;
        road1_color = TL_AMBER;
        road2_color = TL_AMBER;
        traffic_set(1, TL_AMBER);
        traffic_set(2, TL_AMBER);
        setTimer(1, 250U);
        return;
    }
    if (isButtonPressed(3)) {
        enter_manual_phase(MAN_ALL_RED, TL_RED, TL_RED);
    }
}

void fsm_manual_run(void) {
    switch (status) {
        case MAN_INIT:
            // Xoa cac co nut cu tranh kich nham khi moi chuyen che do
            (void)isButtonPressed(1);
            (void)isButtonPressed(2);
            (void)isButtonPressed(3);
            setTimer(0, 0);
            setTimer(2, 0);
            switch (man_target_state) {
                case MAN_RED1_AMBER2:
                    enter_manual_phase(MAN_RED1_AMBER2, TL_RED, TL_AMBER);
                    break;
                case MAN_GREEN1_RED2:
                    enter_manual_phase(MAN_GREEN1_RED2, TL_GREEN, TL_RED);
                    break;
                case MAN_AMBER1_RED2:
                    enter_manual_phase(MAN_AMBER1_RED2, TL_AMBER, TL_RED);
                    break;
                default:
                    enter_manual_phase(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
                    break;
            }
            break;

        case MAN_RED1_GREEN2:
            handle_common_manual_buttons(MAN_RED1_AMBER2, TL_RED, TL_AMBER);
            break;

        case MAN_RED1_AMBER2:
            handle_common_manual_buttons(MAN_GREEN1_RED2, TL_GREEN, TL_RED);
            break;

        case MAN_GREEN1_RED2:
            handle_common_manual_buttons(MAN_AMBER1_RED2, TL_AMBER, TL_RED);
            break;

        case MAN_AMBER1_RED2:
            handle_common_manual_buttons(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
            break;

        case MAN_ALL_AMBER:
            if (isTimerExpired(1)) {
                man_blink_on = !man_blink_on;
                TrafficColor c = man_blink_on ? TL_AMBER : TL_OFF;
                traffic_set(1, c);
                traffic_set(2, c);
                setTimer(1, 250U);
            }
            if (isButtonPressed(0)) {
                status = TUNE_INIT;
            } else if (isButtonPressed(1) || isButtonPressed(2)) {
                enter_manual_phase(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
            } else if (isButtonPressed(3)) {
                enter_manual_phase(MAN_ALL_RED, TL_RED, TL_RED);
            }
            break;

        case MAN_ALL_RED:
            if (isButtonPressed(0)) {
                status = TUNE_INIT;
            } else if (isButtonPressed(1) || isButtonPressed(3)) {
                enter_manual_phase(MAN_RED1_GREEN2, TL_RED, TL_GREEN);
            } else if (isButtonPressed(2)) {
                status = MAN_ALL_AMBER;
                man_blink_on = 1;
                road1_color = TL_AMBER;
                road2_color = TL_AMBER;
                traffic_set(1, TL_AMBER);
                traffic_set(2, TL_AMBER);
                setTimer(1, 250U);
            }
            break;

        default:
            break;
    }
}
