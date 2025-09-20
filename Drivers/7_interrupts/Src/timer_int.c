#include "timers.h"

void tim1_1hz_init(void){
	RCC->APB2ENR |= (1U<<0);//Enable Timer 1
	TIM1->PSC = 16000 - 1;//Set the prescaler value so that the clock gets divided by that
	TIM1->ARR = 1000 - 1; // Set the value to be delayed(value*timeperiod calculated after psc = delay time)
	TIM1->CNT = 0;//Initialize counter to 0
	TIM1->CR1 |= (1U<<0);//Enable clock
}

void tim2_pa0_output_compare(void){
	RCC->AHB1ENR |= (1U<<0);//Enable clock for GPIOA
	GPIOA->MODER |= (1U<<1);//Set to AF mode
	GPIOA->MODER &= ~(1U<<0);
	GPIOA->AFR[0] &= ~(15U<<0);//Set to AF1
	GPIOA->AFR[0] |= (1U<<0);
	RCC->APB1ENR |= (1U<<0);//Enable Timer 2
	TIM2->PSC = 16000 - 1;
	TIM2->ARR = 1000 - 1;
	TIM2->CCMR1 &= ~(7U<<4);//Clear OCMOD bits
	TIM2->CCMR1 |= (3U<<4);//Set Toggle Mode
	TIM2->CCR1 = 999;//Upon reaching CCR1 the flag is generated. This determines the duty cycle
	TIM2->CCER |= (1U<<0);//This is used to enable the CC output and choose active high or low
	TIM2->CNT = 0;//Initialse count to 0
	TIM2->CR1 |= (1U<<0);
}

void tim3_pa6_input_capture(void){
	RCC->AHB1ENR |= (1U<<0);
	GPIOA->MODER |= (1U<<13);
	GPIOA->MODER &= ~(1U<<12);
	GPIOA->AFR[0] &= ~(15U<<24);
	GPIOA->AFR[0] |= (1U<<25);
	RCC->APB1ENR |= (1U<<1);
	TIM3->PSC = 16000 - 1;
	TIM3->CCMR1 = 1;//Set the mode to input capture and in place of ICMOD having 0 will have 1 edge detection
	TIM3->CCER |= (1U<<0);//Choose the polarity of the edge whether falling or rising or both and enable CC in
	TIM3->CR1 |= (1U<<0);
}

void tim2_pwm(void){
	RCC->AHB1ENR |= (1U<<0);
	GPIOA->MODER |= (1U<<1);
	GPIOA->MODER &= ~(1U<<0);
	GPIOA->AFR[0] &= ~(15U<<0);
	GPIOA->AFR[0] |= (1U<<0);
	RCC->APB1ENR |= (1U<<0);
	TIM2->PSC = 16 - 1;
	TIM2->ARR = 100000; //Set the total period
	TIM2->CCMR1 &= ~((1U<<0) | (1U<<1));
	TIM2->CCMR1 &= ~(7U<<4);
	TIM2->CCR1 = 20000; //Set the duty cycle
	TIM2->CCMR1 |= (6U<<4);//Set to PWM mode 1
	TIM2->CCER |= 1; //Set active high or low and pwm enable
	TIM2->CR1 |= (1U<<0);
}

void tim2_2hz_init(void){
	RCC->APB2ENR |= (1U<<0);//Enable Timer 1
	TIM1->PSC = 16000 - 1;//Set the prescaler value so that the clock gets divided by that
	TIM1->ARR = 500 - 1; // Set the value to be delayed(value*timeperiod calculated after psc = delay time)
	TIM1->CNT = 0;//Initialize counter to 0
	TIM1->DIER |= (1U<<0);
	NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
	TIM1->CR1 |= (1U<<0);//Enable clock
}
