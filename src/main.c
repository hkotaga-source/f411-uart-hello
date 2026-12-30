
#include <stdint.h>

#define REG(addr)       (*(volatile uint32_t *)(addr))

#define RCC_BASE        0x40023800
#define RCC_AHB1ENR     REG(RCC_BASE + 0x30)
#define RCC_APB2ENR     REG(RCC_BASE + 0x44)

#define GPIOA_BASE      0x40020000
#define GPIOA_MODER     REG(GPIOA_BASE + 0x00)
#define GPIOA_AFRH      REG(GPIOA_BASE + 0x24)

#define USART1_BASE     0x40011000
#define USART1_SR       REG(USART1_BASE + 0x00)
#define USART1_DR       REG(USART1_BASE + 0x04)
#define USART1_BRR      REG(USART1_BASE + 0x08)
#define USART1_CR1      REG(USART1_BASE + 0x0C)

#define SYST_CSR        REG(0xE000E010)
#define SYST_RVR        REG(0xE000E014)
#define SYST_CVR        REG(0xE000E018)

static volatile uint32_t ticks;

void SysTick_Handler(void)
{
    ticks++;
}

static void uart_init(void)
{
    RCC_AHB1ENR |= (1u << 0);
    RCC_APB2ENR |= (1u << 4);


    GPIOA_MODER &= ~((3u << 18) | (3u << 20));
    GPIOA_MODER |=  ((2u << 18) | (2u << 20));


    GPIOA_AFRH &= ~((0xFu << 4) | (0xFu << 8));
    GPIOA_AFRH |=  ((7u << 4) | (7u << 8));


    USART1_BRR = (8u << 4) | 11u;


    USART1_CR1 = (1u << 13) | (1u << 3) | (1u << 2);
}

static void uart_putc(char c)
{
    while (!(USART1_SR & (1u << 7)))
        ;
    USART1_DR = (uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

static void uart_putu(uint32_t v)
{
    char buf[11];
    int i = 0;
    do {
        buf[i++] = (char)('0' + v % 10);
        v /= 10;
    } while (v);
    while (i)
        uart_putc(buf[--i]);
}

static int uart_getc_nonblock(void)
{
    if (USART1_SR & (1u << 5))
        return (int)(USART1_DR & 0xFF);
    return -1;
}

int main(void)
{

    SYST_RVR = 16000 - 1;
    SYST_CVR = 0;
    SYST_CSR = 7;

    uart_init();
    uart_puts("\r\nSTM32F411 USART1 test, 115200 8N1\r\n");
    uart_puts("type something, it will be echoed back\r\n");

    uint32_t count = 0;
    uint32_t last = ticks;

    for (;;) {
        int c = uart_getc_nonblock();
        if (c >= 0) {
            uart_puts("echo: ");
            uart_putc((char)c);
            uart_puts("\r\n");
        }

        if ((ticks - last) >= 1000) {
            last += 1000;
            uart_puts("hello ");
            uart_putu(count++);
            uart_puts("\r\n");
        }
    }
}
