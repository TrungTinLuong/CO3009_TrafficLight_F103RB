#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

typedef enum {
    DHT20_IDLE = 0,
    DHT20_WAIT_MEAS,
    DHT20_COOLDOWN
} DHT20State;

static DHT20State state = DHT20_IDLE;
static uint8_t wait_cnt = 0;
static uint8_t cooldown_cnt = 0;

static int16_t temp_x10 = 0;
static uint16_t hum_x10 = 0;
static uint8_t data_valid = 0;

static uint8_t dht20_crc8(const uint8_t *data, uint8_t len) {
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            if (crc & 0x80) crc = (uint8_t)((crc << 1) ^ 0x31);
            else crc <<= 1;
        }
    }
    return crc;
}

static void dht20_reset_reg(uint8_t reg) {
    uint8_t tx[3] = {reg, 0x00, 0x00};
    uint8_t rx[3] = {0};
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, tx, 3, 20);
    HAL_Delay(5);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx, 3, 20);
    HAL_Delay(10);
    tx[0] = (uint8_t)(0xB0 | reg);
    tx[1] = rx[1];
    tx[2] = rx[2];
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, tx, 3, 20);
}

void dht20_init(void) {
    HAL_Delay(100);
    uint8_t cmd = 0x71;
    uint8_t status = 0;
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, &cmd, 1, 20) == HAL_OK) {
        HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status, 1, 20);
        if ((status & 0x18) != 0x18) {
            dht20_reset_reg(0x1B);
            dht20_reset_reg(0x1C);
            dht20_reset_reg(0x1E);
        }
    }
    state = DHT20_IDLE;
    wait_cnt = 0;
    cooldown_cnt = 0;
    data_valid = 0;
}

void dht20_read_task(void) {
    switch (state) {
        case DHT20_IDLE: {
            uint8_t cmd[3] = {0xAC, 0x33, 0x00};
            if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, cmd, 3, 20) == HAL_OK) {
                state = DHT20_WAIT_MEAS;
                wait_cnt = 0;
            } else {
                state = DHT20_COOLDOWN;
                cooldown_cnt = 10;
            }
            break;
        }
        case DHT20_WAIT_MEAS: {
            uint8_t buf[7] = {0};
            if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, buf, 7, 20) == HAL_OK) {
                if ((buf[0] & 0x80) != 0) {
                    wait_cnt++;
                    if (wait_cnt >= 5) {
                        state = DHT20_COOLDOWN;
                        cooldown_cnt = 18;
                    }
                    break;
                }
                if (dht20_crc8(buf, 6) == buf[6]) {
                    uint32_t raw_hum = ((uint32_t)buf[1] << 12) |
                                       ((uint32_t)buf[2] << 4) |
                                       ((uint32_t)buf[3] >> 4);
                    uint32_t raw_temp = (((uint32_t)(buf[3] & 0x0F)) << 16) |
                                        ((uint32_t)buf[4] << 8) |
                                        (uint32_t)buf[5];

                    uint16_t h = (uint16_t)(((uint64_t)raw_hum * 1000ULL) >> 20);
                    if (h > 1000) h = 1000;
                    hum_x10 = h;
                    temp_x10 = (int16_t)((((uint64_t)raw_temp * 2000ULL) >> 20) - 500);
                    data_valid = 1;
                }
            }
            state = DHT20_COOLDOWN;
            cooldown_cnt = 19; // 19 * 100ms + 100ms = 2.0s moi chu ky do
            break;
        }
        case DHT20_COOLDOWN:
            if (cooldown_cnt > 0) {
                cooldown_cnt--;
            } else {
                state = DHT20_IDLE;
            }
            break;
        default:
            state = DHT20_IDLE;
            break;
    }
}

int16_t dht20_get_temp_x10(void) {
    return temp_x10;
}

uint16_t dht20_get_hum_x10(void) {
    return hum_x10;
}

uint8_t dht20_is_valid(void) {
    return data_valid;
}
