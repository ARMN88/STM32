/**
 ******************************************************************************
 * @file           : main.c
 * @author         : Abdul Nofal
 * @brief          : Main program body
 ******************************************************************************
 */

#include <stdint.h>
#include <stdio.h>
#include "stm32g491xx.h"
#include "system_stm32g4xx.h"
#include "core_cm4.h"

int main(void)
{
    // Enable GPIOA Clock //
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// Clear Mode Bits and set PA5 to Output //
	GPIOA->MODER &= ~(3U << (5 * 2));
	GPIOA->MODER |= (1U << (5 * 2));

	// Start Off //
	GPIOA->ODR &= ~(1U << 5);

	// Load HSI Value and Enable //
	SysTick->LOAD |= 7999999U;
	SysTick->CTRL |= 7U;

	// Enable Interrupt //
	__NVIC_EnableIRQ(SysTick_IRQn);

	for(;;);
}

void SysTick_Handler(void) {
	// Toggle PA5 //
	GPIOA->ODR ^= (1U << 5);
}
