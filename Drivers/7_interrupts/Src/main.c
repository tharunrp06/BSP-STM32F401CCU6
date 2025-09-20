#include "interrupts.h"

int ch;

int main(){
	led_init();
	//exti_pa0_interrupt();
	uart2_int_init();
	adc_int_init();
	systick_1hz_int();
	tim2_2hz_init();
	while(1){

	}
}

void TIM1_UP_TIM10_IRQHandler(void){
	if(TIM1->SR & (1U<<0)){
		TIM1->SR &= ~(1U<<0);
		led_toggle();
	}
}

void SysTick_Handler(void){
	led_toggle();
}

void ADC_IRQHandler(void){
	if (ADC1->SR & (1U<<1)){
		ch = ADC1->DR;
	}
}

void USART2_IRQHandler(void){
	if(USART2->SR & (1U<<5)){
		ch = USART2->DR;
	}
}

void EXTI0_IRQHandler(void){
	if (EXTI->PR & (1U<<0)){
		EXTI->PR |= (1U<<0);
		led_toggle();
	}
}
