#include "stm32f401xe.h"
#include <stdint.h>
#include <stdio.h>

void GPIO_Init(void);

int main() {
    GPIO_Init();
    while (1) {

    }
}

// External Interrupt Handler Callback
void EXTI1_IRQHandler() {
	// Check if interrupt is from pin PB1
    if (EXTI->PR & EXTI_PR_PR1) {
        GPIOB->ODR ^= GPIO_ODR_OD0; // Toggle LED on PB0
    }
}

// GPIO Initialization Function
void GPIO_Init() {
    // Enable GPIOB clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    // Configure PB0 as output (LED)
    GPIOB->MODER  |= (0x1<<0);

    // Configure PB1 as input with falling edge interrupt
    GPIOB->MODER &= ~(0x3<<2); // Set as Input
    //GPIOB->PUPDR |= (0x1<<2); // Pull-up

    // Configure EXTI line for PB1
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // Enable SYSCFG clock
    SYSCFG->EXTICR[0] |= SYSCFG_EXTICR1_EXTI1_PB; // Map EXTI1 to PB1

    EXTI->IMR |= EXTI_IMR_IM1;  // Unmask EXTI1
    EXTI->FTSR |= EXTI_FTSR_TR1; // Falling edge trigger

    // Enable EXTI1 interrupt in NVIC
    NVIC_EnableIRQ(EXTI1_IRQn );
    // NVIC_EnableIRQ(7);  //Another Method.
}
