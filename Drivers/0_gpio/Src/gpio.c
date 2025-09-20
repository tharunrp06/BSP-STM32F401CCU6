/*
 * gpio.c
 *
 *  Created on: Sep 13, 2025
 *      Author: Tharun
 */

#include "gpio.h"

void led_init(void){
	RCC->AHB1ENR |= (1U<<2);
	GPIOC->MODER |= (1U<<26);
	GPIOC->MODER &= ~(1U<<27);
}

void led_toggle(void){
	GPIOC->ODR ^= (1U<<13);
}


