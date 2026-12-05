#ifndef BMP581_H
#define BMP581_H

#include <stdint.h>

/*
 * STM32CubeIDE projects normally provide main.h. If your project uses a
 * different HAL header, define BMP581_HAL_HEADER before including this file.
 */
#ifndef BMP581_HAL_HEADER
#define BMP581_HAL_HEADER "main.h"
#endif
#include BMP581_HAL_HEADER

#ifdef __cplusplus
extern "C" {
#endif

/* BMP581's 7-bit I2C addresses. The driver shifts these for STM32 HAL. */
#define BMP581_I2C_ADDRESS_LOW   0x46U
#define BMP581_I2C_ADDRESS_HIGH  0x47U

/* Change this if your I2C bus needs longer than 100 ms for a transaction. */
#ifndef BMP581_I2C_TIMEOUT_MS
#define BMP581_I2C_TIMEOUT_MS    100U
#endif

typedef struct
{
    I2C_HandleTypeDef *hi2c;
    uint16_t address;
} BMP581_t;

/* Checks the sensor ID and resets the BMP581 to a known state. */
HAL_StatusTypeDef BMP581_Init(BMP581_t *sensor,
                              I2C_HandleTypeDef *hi2c,
                              uint8_t i2c_address);

/* Starts temperature and pressure measurements at 10 Hz. */
HAL_StatusTypeDef BMP581_Start10Hz(BMP581_t *sensor);

/* Reports whether a new measurement is ready (ready is 0 or 1). */
HAL_StatusTypeDef BMP581_IsDataReady(BMP581_t *sensor, uint8_t *ready);

/* Reads the latest pressure in Pa and temperature in degrees C. */
HAL_StatusTypeDef BMP581_Read(BMP581_t *sensor,
                              float *pressure_pa,
                              float *temperature_c);

#ifdef __cplusplus
}
#endif

#endif
