# STM32 Clock System Notes

一个 STM32 时钟小系统的学习与设计笔记。目标是围绕 74HC595 级联显示、软件时间基准、按键/串口调时和程序分层，先把系统结构想清楚。

## Project Goal

Build a small STM32 clock system that can:

- display time/date
- refresh display every second
- adjust time by keys or UART commands
- use a layered code architecture
- optionally add lighting effects or brightness behavior

## Learning Focus

- STM32 project structure with CubeMX / HAL
- GPIO bit-bang control for 74HC595
- cascaded 74HC595 byte output
- display refresh logic
- software time base from timer ticks
- key scanning and UART command handling
- separating driver, display, clock and interaction modules

## Suggested Architecture

```text
main.c       -> initialization and main loop scheduling
bsp_595.c   -> low-level 74HC595 shift/latch driver
display.c   -> convert time values to display bytes
clock.c     -> time variables, carry logic and adjustment
key.c       -> key scan and debounce
uart_cmd.c  -> simple UART command parsing
```

## Files

- `docs/system-design.md`: detailed design notes
- `src/bsp_595_pseudocode.c`: minimal 74HC595 sending logic

This repository is a planning and learning repo, not a finished STM32 firmware project yet.
