# STM32F411 USART1 hello

Bare-metal UART test for the STM32F411CEU6 Black Pill. No HAL, no CubeMX.

- Clock: 16 MHz HSI (reset default)
- USART1 on PA9 (TX) / PA10 (RX), AF7, 115200 8N1
- SysTick at 1 ms; prints `hello N` every second and echoes any received byte

## Wiring (USB-UART adapter at 3.3 V)

| Adapter | Black Pill |
| ------- | ---------- |
| RX      | A9         |
| TX      | A10        |
| GND     | G          |

## Build and flash

Needs `arm-none-eabi-gcc` and `dfu-util`.

1. Hold BOOT0, tap NRST, release BOOT0 (board enters USB DFU mode).
2. `make flash`
3. `picocom -b 115200 /dev/ttyUSB0`
