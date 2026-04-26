#include <stdint.h>

/*
 * Pseudocode for a GPIO bit-banged 74HC595 driver.
 * Replace DATA_HIGH/DATA_LOW/SRCLK_PULSE/RCLK_PULSE with HAL_GPIO_WritePin calls.
 */

#define DATA_HIGH()     do { } while (0)
#define DATA_LOW()      do { } while (0)
#define SRCLK_PULSE()   do { } while (0)
#define RCLK_PULSE()    do { } while (0)

void HC595_ShiftByte(uint8_t data)
{
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        if (data & 0x80)
        {
            DATA_HIGH();
        }
        else
        {
            DATA_LOW();
        }

        SRCLK_PULSE();
        data <<= 1;
    }
}

void HC595_SendBytes(const uint8_t *buffer, uint8_t length)
{
    uint8_t i;

    for (i = 0; i < length; i++)
    {
        HC595_ShiftByte(buffer[i]);
    }

    RCLK_PULSE();
}
