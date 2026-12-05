# BMP581 STM32 HAL driver

This is a simple C driver for reading pressure and temperature from a Bosch BMP581 barometer in an STM32CubeIDE project. It uses the STM32 HAL I2C functions.

## Add it to STM32CubeIDE

1. Copy `include/bmp581.h` into your project's `Core/Inc` folder.
2. Copy `src/bmp581.c` into your project's `Core/Src` folder.
3. In STM32CubeMX, enable an I2C peripheral and generate code.
4. Include `bmp581.h` and your generated `i2c.h` file where you use the sensor.

The driver takes the BMP581's normal 7-bit address (`0x46` or `0x47`) and shifts it correctly for STM32 HAL.

## Example

Call this after `HAL_Init()` and `MX_I2C1_Init()`:

```c
#include "bmp581.h"
#include "i2c.h"

BMP581_t bmp581;
float pressure_pa;
float temperature_c;

if (BMP581_Init(&bmp581, &hi2c1, BMP581_I2C_ADDRESS_LOW) != HAL_OK)
{
    Error_Handler();
}

if (BMP581_Start10Hz(&bmp581) != HAL_OK)
{
    Error_Handler();
}
```

Then, in your main loop, only read after a new value is ready:

```c
uint8_t ready;

if (BMP581_IsDataReady(&bmp581, &ready) == HAL_OK && ready != 0U)
{
    if (BMP581_Read(&bmp581, &pressure_pa, &temperature_c) != HAL_OK)
    {
        Error_Handler();
    }
}
```

`pressure_pa` is pressure in pascals and `temperature_c` is temperature in degrees Celsius. The driver uses normal mode at 10 Hz, 16x pressure oversampling, and 1x temperature oversampling.

## Notes

- Choose `BMP581_I2C_ADDRESS_LOW` or `BMP581_I2C_ADDRESS_HIGH` based on the sensor's SDO wiring.
- The default I2C transaction timeout is 100 ms. You can change it by defining `BMP581_I2C_TIMEOUT_MS` before including `bmp581.h`.
- This driver uses the BMP581 chip IDs `0x50` and `0x51` accepted by Bosch's official driver.

## References

- [Bosch BMP581 datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmp581-ds004.pdf)
- [Bosch BMP5 Sensor API](https://github.com/boschsensortec/BMP5_SensorAPI)
- [STMicroelectronics HAL user manual](https://www.st.com/resource/en/user_manual/dm00105879-stm32-cortex-microcontroller-hal-and-low-layer-drivers-user-manual-stmicroelectronics.pdf)
