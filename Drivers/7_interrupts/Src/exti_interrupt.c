#include "interrupts.h"

void exti_pa0_interrupt(void){

	RCC->AHB1ENR |= (1U<<0);//Enable clock for GPIOA
	GPIOA->MODER &= ~((1U<<0) | (1U<<1));//Set the PIN) as Input
	GPIOA->PUPDR |= (1U<<1);//Enable Pull Down
	GPIOA->PUPDR &= ~(1U<<0);
	RCC->APB2ENR |= (1U<<14);//Enable Clock for SYSCFG
	SYSCFG->EXTICR[0] &= ~(0xF);//Set PortA as channel for EXTI
	EXTI->IMR |= (1U<<0);//Unmask the PIN0
	EXTI->RTSR |= (1U<<0);//Use Rising Edge as Interrupt
	NVIC_EnableIRQ(EXTI0_IRQn);
	NVIC_SetPriority(EXTI0_IRQn,4);

}

