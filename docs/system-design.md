# STM32 Clock System Design Notes

## Goal

The project is not about a complex algorithm. It is a small embedded application system:

```text
STM32 startup
-> initialize GPIO / timer / UART
-> initialize 74HC595 driver
-> initialize time variables
-> main loop
   -> scan keys
   -> handle UART commands
   -> update time
   -> generate display bytes
   -> refresh 74HC595 output
```

## 74HC595

74HC595 is a serial-in parallel-out shift register. The MCU sends bits one by one, and the chip updates several output pins after a latch pulse.

Important pins:

- `SER / DS`: serial data input
- `SRCLK / SHCP`: shift clock
- `RCLK / STCP`: latch clock
- `OE`: output enable
- `Q0 ~ Q7`: parallel outputs
- `Q7'`: cascade output

The basic idea:

1. Put one bit on the data pin.
2. Toggle the shift clock.
3. Repeat for 8 bits or more.
4. Toggle the latch clock once to update outputs.

For cascaded chips, send multiple bytes continuously, then latch once.

## Module Responsibilities

### `bsp_595.c / bsp_595.h`

Only handles:

- sending bits/bytes
- generating shift clock pulses
- generating latch pulses

It should not know the current time.

### `display.c / display.h`

Only handles:

- converting time values to display bytes
- refreshing output buffer
- mapping digits to segment/LED patterns

### `clock.c / clock.h`

Only handles:

- year/month/day/hour/minute/second variables
- one-second tick update
- carry logic such as `59 -> 00 + minute`
- time adjustment APIs

### `key.c / uart_cmd.c`

Only handles:

- key scanning and debounce
- UART command parsing
- calling clock adjustment APIs

### `main.c`

Only handles:

- initialization
- main loop scheduling

## First Milestone

Do not start from advanced effects. The first stable version should only include:

- GPIO simulated 74HC595 sending
- software time variables
- 1 second time base
- display refresh framework
- key or UART adjustment

## Deferred

- high-precision time synchronization
- complex brightness control
- RTOS
- full hardware SPI optimization
- complex command framework
