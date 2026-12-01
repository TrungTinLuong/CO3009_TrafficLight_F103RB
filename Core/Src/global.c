#include <stdio.h>
#include <string.h>
#include "global.h"
#include "lcd.h"
#include "dht20.h"

SystemState status = SYS_SPLASH;
SystemState man_target_state = MAN_RED1_GREEN2;

uint8_t time_red = 5;
uint8_t time_amber = 2;
uint8_t time_green = 3;

uint8_t temp_red = 5;
uint8_t temp_amber = 2;
uint8_t temp_green = 3;

TrafficColor road1_color = TL_RED;
TrafficColor road2_color = TL_RED;
uint8_t countdown_1 = 5;
uint8_t countdown_2 = 3;

uint8_t tune_blink_on = 1;
TuneMessageType tune_msg_type = TUNE_MSG_NONE;

static char prev_line0[17] = "";
static char prev_line1[17] = "";

static char color_to_char(TrafficColor c) {
    switch (c) {
        case TL_RED:   return 'R';
        case TL_AMBER: return 'A';
        case TL_GREEN: return 'G';
        default:       return '-';
    }
}

static const char* color_to_str3(TrafficColor c) {
    switch (c) {
        case TL_RED:   return "RED";
        case TL_AMBER: return "AMB";
        case TL_GREEN: return "GRN";
        default:       return "OFF";
    }
}

void global_init(void) {
    status = SYS_SPLASH;
    man_target_state = MAN_RED1_GREEN2;
    time_red = 5;
    time_amber = 2;
    time_green = 3;
    temp_red = time_red;
    temp_amber = time_amber;
    temp_green = time_green;
    road1_color = TL_RED;
    road2_color = TL_RED;
    traffic_set(1, TL_RED);
    traffic_set(2, TL_RED);
    prev_line0[0] = '\0';
    prev_line1[0] = '\0';
}

void lcd_update_task(void) {
    char line0[17];
    char line1[17];

    // Tao dong 0 theo che do hien tai
    if (status == SYS_SPLASH) {
        snprintf(line0, sizeof(line0), "TRAFFIC LIGHT   ");
        snprintf(line1, sizeof(line1), "CO3009 - F103RB ");
    } else if (status >= AUTO_INIT && status <= AUTO_AMBER1_RED2) {
        snprintf(line0, sizeof(line0), "AUTO 1:%c%02d 2:%c%02d",
                 color_to_char(road1_color), countdown_1,
                 color_to_char(road2_color), countdown_2);
    } else if (status >= MAN_INIT && status <= MAN_ALL_RED) {
        if (status == MAN_ALL_AMBER) {
            snprintf(line0, sizeof(line0), "MAN  ALL AMBER! ");
        } else if (status == MAN_ALL_RED) {
            snprintf(line0, sizeof(line0), "MAN  ALL RED!   ");
        } else {
            snprintf(line0, sizeof(line0), "MAN  1:%s 2:%s",
                     color_to_str3(road1_color), color_to_str3(road2_color));
        }
    } else {
        // Che do TUNING
        if (status == TUNE_RED) {
            snprintf(line0, sizeof(line0), "TUNE RED  : %02ds ", temp_red);
        } else if (status == TUNE_AMBER) {
            snprintf(line0, sizeof(line0), "TUNE AMB  : %02ds ", temp_amber);
        } else {
            snprintf(line0, sizeof(line0), "TUNE GRN  : %02ds ", temp_green);
        }
    }

    // Tao dong 1 (Splash da gan o tren; Tuning hien thoi gian/thong bao; Auto/Man hien DHT20)
    if (status != SYS_SPLASH) {
        if (status >= TUNE_INIT && status <= TUNE_SAVED_DELAY) {
            if (tune_msg_type == TUNE_MSG_ERR) {
                snprintf(line1, sizeof(line1), "ERR: R != G + A!");
            } else if (tune_msg_type == TUNE_MSG_SAVED) {
                snprintf(line1, sizeof(line1), "SAVED! OK       ");
            } else {
                snprintf(line1, sizeof(line1), "R%02d A%02d G%02d     ",
                         temp_red, temp_amber, temp_green);
            }
        } else {
            if (dht20_is_valid()) {
                int16_t t = dht20_get_temp_x10();
                uint16_t h = dht20_get_hum_x10();
                int16_t t_abs = (t < 0) ? -t : t;
                snprintf(line1, sizeof(line1), "T:%s%d.%dC H:%d.%d%%",
                         (t < 0) ? "-" : "", (int)(t_abs / 10), (int)(t_abs % 10),
                         (int)(h / 10), (int)(h % 10));
            } else {
                snprintf(line1, sizeof(line1), "T:--.-C H:--.-%% ");
            }
        }
    }

    // Chi gui I2C ra LCD khi noi dung dong thuc su thay doi (khong nhap nhay man hinh)
    if (strcmp(line0, prev_line0) != 0) {
        lcd_print_line(0, line0);
        strncpy(prev_line0, line0, sizeof(prev_line0));
    }
    if (strcmp(line1, prev_line1) != 0) {
        lcd_print_line(1, line1);
        strncpy(prev_line1, line1, sizeof(prev_line1));
    }
}
