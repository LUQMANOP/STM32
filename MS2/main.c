
#include "stm32f4xx.h"

void USART2_init(void)
{
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= (1U << 0);
    RCC->APB1ENR |= (1U << 17);

    // Configure PA2 and PA3 as Alternate Function
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));

    // Select AF7 for USART2 on PA2 and PA3
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |=  ((7U << 8) | (7U << 12));

    // Set baud rate to 9600 at 16 MHz
    USART2->BRR = (104U << 4) | 3U;  // 0x0683

    // Enable transmitter and receiver
    USART2->CR1 = (1U << 3) | (1U << 2);

    // Enable USART2
    USART2->CR1 |= (1U << 13);
}

void uart_write(uint8_t c)
{
    // Wait until transmit data register is empty
    while (!(USART2->SR & (1U << 7)))
    {
    }

    USART2->DR = (uint8_t)c;
}

void uart_print(const char *str)
{
    while (*str)
    {
        uart_write(*str++);
    }
}

int main(void)
{
    USART2_init();

    // Enable GPIOC clock for button B1
    RCC->AHB1ENR |= (1U << 2);

    // Configure PC13 as input
    GPIOC->MODER &= ~(3U << (13 * 2));

    // Enable internal pull-up for PC13
    GPIOC->PUPDR &= ~(3U << (13 * 2));
    GPIOC->PUPDR |=  (1U << (13 * 2));

    // Display startup message
    uart_print("\r\n[SYSTEM] Milestone 2 USART2 Telemetry Ready.\r\n");

    uint32_t prev_state = 1;

    while (1)
    {
        // Read button state
        uint32_t current_state =
            (GPIOC->IDR & (1U << 13)) ? 1U : 0U;

        // Detect button press (HIGH to LOW)
        if (prev_state == 1U && current_state == 0U)
        {
            uart_print("EVENT: Button Pressed!\r\n");

            // Simple debounce delay
            for (volatile int i = 0; i < 100000; i++)
            {
            }
        }

        prev_state = current_state;
    }
}
