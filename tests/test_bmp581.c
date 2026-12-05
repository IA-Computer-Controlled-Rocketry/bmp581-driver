#include "bmp581.h"

#include <assert.h>
#include <string.h>

static uint8_t registers[256];
static uint8_t written_registers[4];
static uint8_t written_values[4];
static uint8_t write_count;
static uint16_t last_address;
static uint32_t total_delay_ms;

HAL_StatusTypeDef HAL_I2C_Mem_Read(I2C_HandleTypeDef *hi2c,
                                   uint16_t device_address,
                                   uint16_t memory_address,
                                   uint16_t memory_address_size,
                                   uint8_t *data,
                                   uint16_t length,
                                   uint32_t timeout)
{
    (void)hi2c;
    (void)memory_address_size;
    (void)timeout;
    last_address = device_address;
    memcpy(data, &registers[memory_address], length);
    return HAL_OK;
}

HAL_StatusTypeDef HAL_I2C_Mem_Write(I2C_HandleTypeDef *hi2c,
                                    uint16_t device_address,
                                    uint16_t memory_address,
                                    uint16_t memory_address_size,
                                    uint8_t *data,
                                    uint16_t length,
                                    uint32_t timeout)
{
    (void)hi2c;
    (void)memory_address_size;
    (void)timeout;
    assert(length == 1U);
    last_address = device_address;
    written_registers[write_count] = (uint8_t)memory_address;
    written_values[write_count] = data[0];
    write_count++;
    return HAL_OK;
}

void HAL_Delay(uint32_t milliseconds)
{
    total_delay_ms += milliseconds;
}

int main(void)
{
    BMP581_t sensor;
    I2C_HandleTypeDef i2c;
    uint8_t ready;
    float pressure;
    float temperature;

    assert(BMP581_Init(&sensor, &i2c, 0x00U) == HAL_ERROR);
    registers[0x01] = 0x50;
    assert(BMP581_Init(&sensor, &i2c, BMP581_I2C_ADDRESS_LOW) == HAL_OK);
    assert(last_address == 0x8CU);
    assert(total_delay_ms == 4U);
    assert(written_registers[0] == 0x7EU && written_values[0] == 0xB6U);

    assert(BMP581_Start10Hz(&sensor) == HAL_OK);
    assert(written_registers[1] == 0x37U && written_values[1] == 0xDCU);
    assert(written_registers[2] == 0x36U && written_values[2] == 0x60U);
    assert(written_registers[3] == 0x37U && written_values[3] == 0xDDU);

    registers[0x27] = 0x01U;
    assert(BMP581_IsDataReady(&sensor, &ready) == HAL_OK && ready == 1U);

    /* -1.5 C is -98304 in Q8.16; 101325 Pa is 6484800 in Q18.6. */
    registers[0x1D] = 0x00U;
    registers[0x1E] = 0x80U;
    registers[0x1F] = 0xFEU;
    registers[0x20] = 0x40U;
    registers[0x21] = 0xF3U;
    registers[0x22] = 0x62U;
    assert(BMP581_Read(&sensor, &pressure, &temperature) == HAL_OK);
    assert(pressure == 101325.0f && temperature == -1.5f);

    return 0;
}
