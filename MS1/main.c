 #include "stm32f4xx.h"

 void delay_ms(uint32_t ms) {
		volatile uint32_t count = ms * 1600U; // ~1 ms at 16 MHz; calibrate on a scope
		while (count > 0) {
			count--;
		 }
}

 int main(void) {
		// 1. Enable AHB1 peripheral clock for GPIOA
		RCC->AHB1ENR |= (1U << 0);

		// 2. Clear MODER5 field (bits 11:10), then set to 01 (General Output)
		GPIOA->MODER &= ~(3U << (5 * 2));
		GPIOA->MODER |= (1U << (5 * 2));

		// 3. Configure output type as Push-Pull (OT5 = 0)
		GPIOA->OTYPER &= ~(1U << 5);

		// 4. Ensure no pull-up / pull-down (PUPDR5 = 00)
		GPIOA->PUPDR &= ~(3U << (5 * 2));

		while (1) {
			// Atomic pin control via BSRR
			GPIOA->BSRR = (1U << 5); // Turn LED on
			delay_ms(500);
			GPIOA->BSRR = (1U << (5 + 16)); // Turn LED off
			delay_ms(500);
			
			GPIOA->BSRR = (1U << 5); // Turn LED on
			delay_ms(500);
			GPIOA->BSRR = (1U << (5 + 16)); // Turn LED off
			delay_ms(500);
			
			GPIOA->BSRR = (1U << 5); // Turn LED on
			delay_ms(500);
			GPIOA->BSRR = (1U << (5 + 16)); // Turn LED off
			delay_ms(500);
		}
 }