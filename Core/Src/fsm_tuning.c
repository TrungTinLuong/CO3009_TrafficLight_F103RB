#include "fsm_tuning.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "button.h"

static void blink_tuning_color(TrafficColor color) {
    if (isTimerExpired(1)) {
        tune_blink_on = !tune_blink_on;
        setTimer(1, 250U);
    }
    TrafficColor out = tune_blink_on ? color : TL_OFF;
    traffic_set(1, out);
    traffic_set(2, out);
}

static void inc_time_val(uint8_t *val) {
    if (*val >= 99) {
        *val = 1;
    } else {
        (*val)++;
    }
    tune_msg_type = TUNE_MSG_NONE;
}

static void handle_confirm_button(void) {
    if (isButtonPressed(3)) {
        // Rang buoc hop le: Thoi gian Do = Xanh + Vang, moi den >= 1s
        if (temp_red >= 2 && temp_green >= 1 && temp_amber >= 1 &&
            temp_red == (uint8_t)(temp_green + temp_amber)) {
            time_red = temp_red;
            time_amber = temp_amber;
            time_green = temp_green;
            tune_msg_type = TUNE_MSG_SAVED;
            status = TUNE_SAVED_DELAY;
            setTimer(3, 1000U); // Hien "SAVED! OK" 1s roi vao AUTO
        } else {
            tune_msg_type = TUNE_MSG_ERR;
            setTimer(3, 2000U); // Hien bao loi 2s, giu nguyen o che do TUNING
        }
    }
}

static void check_reset_default_hold(void) {
    // Nhan giu Nut 2 >= 1s de dua nhanh ve mac dinh (5, 2, 3)
    if (isButtonLongPressed(1)) {
        temp_red = 5;
        temp_amber = 2;
        temp_green = 3;
        tune_msg_type = TUNE_MSG_NONE;
    }
}

void fsm_tuning_run(void) {
    // Tu tat dong thong bao loi sau 2s
    if (tune_msg_type == TUNE_MSG_ERR && isTimerExpired(3)) {
        tune_msg_type = TUNE_MSG_NONE;
    }

    switch (status) {
        case TUNE_INIT:
            (void)isButtonPressed(1);
            (void)isButtonPressed(2);
            (void)isButtonPressed(3);
            temp_red = time_red;
            temp_amber = time_amber;
            temp_green = time_green;
            tune_blink_on = 1;
            tune_msg_type = TUNE_MSG_NONE;
            setTimer(1, 250U);
            traffic_set(1, TL_RED);
            traffic_set(2, TL_RED);
            status = TUNE_RED;
            break;

        case TUNE_RED:
            blink_tuning_color(TL_RED);
            if (isButtonPressed(0)) {
                status = AUTO_INIT; // Huy ban nhap, ve AUTO voi gia tri cu
            } else if (isButtonPressed(1)) {
                tune_msg_type = TUNE_MSG_NONE;
                tune_blink_on = 1;
                setTimer(1, 250U);
                status = TUNE_AMBER;
            } else {
                if (isButtonPressed(2) || isButtonLongPressed(2)) {
                    inc_time_val(&temp_red);
                }
                check_reset_default_hold();
                handle_confirm_button();
            }
            break;

        case TUNE_AMBER:
            blink_tuning_color(TL_AMBER);
            if (isButtonPressed(0)) {
                status = AUTO_INIT;
            } else if (isButtonPressed(1)) {
                tune_msg_type = TUNE_MSG_NONE;
                tune_blink_on = 1;
                setTimer(1, 250U);
                status = TUNE_GREEN;
            } else {
                if (isButtonPressed(2) || isButtonLongPressed(2)) {
                    inc_time_val(&temp_amber);
                }
                check_reset_default_hold();
                handle_confirm_button();
            }
            break;

        case TUNE_GREEN:
            blink_tuning_color(TL_GREEN);
            if (isButtonPressed(0)) {
                status = AUTO_INIT;
            } else if (isButtonPressed(1)) {
                tune_msg_type = TUNE_MSG_NONE;
                tune_blink_on = 1;
                setTimer(1, 250U);
                status = TUNE_RED;
            } else {
                if (isButtonPressed(2) || isButtonLongPressed(2)) {
                    inc_time_val(&temp_green);
                }
                check_reset_default_hold();
                handle_confirm_button();
            }
            break;

        case TUNE_SAVED_DELAY:
            // Giu den tat an toan trong 1s hien thi "SAVED! OK"
            traffic_off_all();
            if (isTimerExpired(3)) {
                tune_msg_type = TUNE_MSG_NONE;
                status = AUTO_INIT;
            }
            break;

        default:
            break;
    }
}
