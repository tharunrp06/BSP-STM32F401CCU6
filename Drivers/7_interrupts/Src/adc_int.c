#include "adc.h"

void adc_int_init(void){
	RCC->AHB1ENR |= (1U<<1);//Enable clock for GPIOA
	GPIOA->MODER |= (1U<<2) | (1U<<3);//Set this as Analog Mode
	RCC->APB2ENR |= (1U<<8); // Enable clock for ADC
	ADC1->SQR3 = (1U<<0); //Set the value as 1 in the sequence 1
	ADC1->SQR1 = 0; //Set the length as 1(0 stands for 1 here)
	ADC1->CR1 |= (1U<<5); //Set the EOCIE for interrupt enable
	NVIC_EnableIRQ(ADC_IRQn);//Enable NVIC for ADC
	ADC1->CR2 |= (1U<<0); //Enable ADC
}

void adc_start_conversion(void){
	ADC1->CR2 |= (1U<<1); //Enable CONT for continuous conversion
	ADC1->CR2 |= (1U<<30); //Enable SWSTRT for conversion start
}

int adc_read(void){
	while(!(ADC1->SR & (1U<<1))){} //Check for EOC
	return ADC1->DR; //Return the value read in the ADC
}
