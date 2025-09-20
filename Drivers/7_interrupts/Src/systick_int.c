#include "systick.h"

void delay_ms(int quanta){
	SysTick->VAL = 0;
	SysTick->LOAD = 16000000 - 1;
	SysTick->CTRL |= (1U<<2) | (1U<<0);
	for (int i = 0 ; i < quanta ; i++){
		while(!(SysTick->CTRL & (1U<<16))){}
	}
	SysTick->CTRL = 0;
}

void systick_1hz_int(void){
	SysTick->VAL = 0;
	SysTick->LOAD = 16000000 - 1;
	SysTick->CTRL |= (1U<<1);
	NVIC_EnableIRQ(SysTick_IRQn);
	SysTick->CTRL |= (1U<<2) | (1U<<0);
}
