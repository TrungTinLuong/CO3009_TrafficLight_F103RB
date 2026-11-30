#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include <stdint.h>

#define DHT20_I2C_ADDR (0x38 << 1)

void dht20_init(void);
void dht20_read_task(void);        // Goi moi 100ms boi Scheduler (tu dong do moi 2s)
int16_t dht20_get_temp_x10(void);  // Nhiet do * 10 (vd: 285 = 28.5 C)
uint16_t dht20_get_hum_x10(void);  // Do am * 10 (vd: 654 = 65.4 %)
uint8_t dht20_is_valid(void);      // 1 neu da co du lieu hop le

#endif /* INC_DHT20_H_ */
