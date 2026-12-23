#include <stdint.h>

// Base addresses for STM32F411
#define RCC_BASE        0x40023800UL
#define GPIOA_BASE      0x40020000UL
#define GPIOD_BASE      0x40020C00UL
#define USART2_BASE     0x40004400UL

// RCC registers
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))

// GPIOA registers (PA2 = USART2_TX, PA3 = USART2_RX on AF7)
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + 0x20)) // Pins 0..7

// GPIOD registers (LED on PD12)
#define GPIOD_MODER     (*(volatile uint32_t *)(GPIOD_BASE + 0x00))
#define GPIOD_BSRR      (*(volatile uint32_t *)(GPIOD_BASE + 0x18))

// USART2 registers (on APB1 bus)
#define USART2_SR       (*(volatile uint32_t *)(USART2_BASE + 0x00)) // Status Register
#define USART2_DR       (*(volatile uint32_t *)(USART2_BASE + 0x04)) // Data Register
#define USART2_BRR      (*(volatile uint32_t *)(USART2_BASE + 0x08)) // Baud Rate Register
#define USART2_CR1      (*(volatile uint32_t *)(USART2_BASE + 0x0C)) // Control Register 1

static void uart2_init(void) {
    // 1. Enable clocks for GPIOA (bit 0), GPIOD (bit 3) on AHB1, and USART2 (bit 17) on APB1
    RCC_AHB1ENR |= (1U << 0) | (1U << 3);
    RCC_APB1ENR |= (1U << 17);

    // 2. Configure PA2 (TX) and PA3 (RX) as Alternate Function mode (10)
    GPIOA_MODER &= ~((3U << (2 * 2)) | (3U << (3 * 2)));
    GPIOA_MODER |=  ((2U << (2 * 2)) | (2U << (3 * 2)));

    // 3. Select AF7 (0111) for both PA2 and PA3 in GPIOA_AFRL
    GPIOA_AFRL &= ~((0xFU << (2 * 4)) | (0xFU << (3 * 4)));
    GPIOA_AFRL |=  ((7U   << (2 * 4)) | (7U   << (3 * 4)));

    // 4. Configure PD12 as General Purpose Output (01)
    GPIOD_MODER &= ~(3U << (12 * 2));
    GPIOD_MODER |=  (1U << (12 * 2));

    // 5. Configure Baud Rate = 115200 bps (16 MHz HSI clock)
    USART2_BRR = (8U << 4) | 11U;

    // 6. Enable Receiver (RE = Bit 2), Transmitter (TE = Bit 3), and USART2 (UE = Bit 13)
    USART2_CR1 = (1U << 2) | (1U << 3) | (1U << 13);
}

static void uart2_write_char(char c) {
    while (!(USART2_SR & (1U << 7))) { // Wait for TXE (Bit 7)
    }
    USART2_DR = (uint8_t)c;
}

static void uart2_write_string(const char *str) {
    while (*str) {
        uart2_write_char(*str++);
    }
}

static char uart2_read_char(void) {
    while (!(USART2_SR & (1U << 5))) { // Wait for RXNE (Bit 5: Read Data Register Not Empty)
    }
    return (char)(USART2_DR & 0xFFU);
}

int main(void) {
    uart2_init();
    uart2_write_string("STM32F411 Ready! Press '1' (ON), '0' (OFF):\r\n");

    for (;;) {
        char cmd = uart2_read_char();
        uart2_write_char(cmd); // Echo back what you typed

        if (cmd == '1') {
            GPIOD_BSRR = (1U << 12);         // Atomic SET PD12 HIGH
            uart2_write_string(" -> LED ON\r\n");
        } else if (cmd == '0') {
            GPIOD_BSRR = (1U << (12 + 16));  // Atomic RESET PD12 LOW
            uart2_write_string(" -> LED OFF\r\n");
        } else {
            uart2_write_string(" -> Unknown command\r\n");
        }
    }
}
