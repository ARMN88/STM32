/**
 ******************************************************************************
 * @file           : main.c
 * @author         : ARMN88
 * @brief          : Main program body
 ******************************************************************************
 */

#include <stdint.h>
#include "stm32g491xx.h"
#include "core_cm4.h"

int main(void)
{
	// Turn On 24MHz HSE //
	RCC->CR |= 1U << 16;
	while((RCC->CR & (1U << 17)) != 1U << 17);

	// Set System Clock to HSE //
	RCC->CFGR = (RCC->CFGR & ~3U) | 2U;
	while((RCC->CFGR & (3U << 2)) != 2U << 2);

    // Enable GPIOA Clock //
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// Clear Mode Bits and set PA5 to Output //
	GPIOA->MODER &= ~(3U << (5 * 2));
	GPIOA->MODER |= (1U << (5 * 2));

	// Start Off //
	GPIOA->ODR &= ~(1U << 5);

	// Load HSI Value and Enable //
	SysTick->LOAD = 11999999U;
	SysTick->CTRL |= 7U;

	for(;;);
}

void SysTick_Handler(void) {
	// Toggle PA5 //
	GPIOA->ODR ^= (1U << 5);
}
