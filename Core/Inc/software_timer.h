#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS   5
#define TIMER_CYCLE  10  // 10ms moi tick

void timer_init(void);
void setTimer(uint8_t index, uint32_t duration_ms);
uint8_t isTimerExpired(uint8_t index);
void timer_run(void);    // Goi moi 10ms boi Scheduler

#endif /* INC_SOFTWARE_TIMER_H_ */
