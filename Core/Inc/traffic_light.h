#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    TL_OFF = 0,
    TL_AMBER,
    TL_GREEN,
    TL_RED
} TrafficColor;

void traffic_init(void);
void traffic_set(uint8_t road, TrafficColor color);
void traffic_off_all(void);

#endif /* INC_TRAFFIC_LIGHT_H_ */
