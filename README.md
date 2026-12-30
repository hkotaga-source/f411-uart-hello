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

## Hardware setup

STM32F411CEU6 Black Pill (flashed and powered over USB-C) and an FT232RL USB-UART adapter, jumper set to 3.3 V. Three wires: adapter RXD to A9 (USART1 TX), adapter TXD to A10 (USART1 RX), GND to G.

![Bench setup](docs/images/01_setup_overview.jpg)

![Wiring between the adapter and the board](docs/images/02_wiring.jpg)

| Black Pill (STM32F411CEU6) | FT232RL adapter |
| --- | --- |
| ![Black Pill close-up](docs/images/03_blackpill_closeup.jpg) | ![FT232RL adapter](docs/images/04_ft232_adapter.jpg) |

![Board running](docs/images/05_blackpill_running.jpg)

![Bench with USB hub](docs/images/06_bench_with_usb_hub.jpg)

## Results on hardware

Tested on an STM32F411CEU6 Black Pill with an FT232RL USB-UART adapter on Fedora Linux.

**Chip in DFU mode.** `dfu-util -l` lists the internal flash as 4×16 KB + 64 KB + 3×128 KB = 512 KB, which matches the STM32F411CE.

![dfu-util device list](docs/images/04_dfu_device_list.png)

**Build and flash.** The 616-byte image is built with `arm-none-eabi-gcc` and written over USB DFU.

![Build and DFU flash](docs/images/01_build_and_dfu_flash.png)

**UART output.** The board prints `hello N` once a second, timed by SysTick.

![UART output](docs/images/02_uart_output.png)

**Receive test.** Each typed character comes back as `echo: <char>` between the counter lines.

![Echo test](docs/images/03_echo_test.png)
