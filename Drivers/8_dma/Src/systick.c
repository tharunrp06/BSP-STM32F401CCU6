#include "systick.h"

void delay_ms(int quanta){
	SysTick->VAL = 0;
	SysTick->LOAD = 16000;
	SysTick->CTRL |= (1U<<2) | (1U<<0);
	for (int i = 0 ; i < quanta ; i++){
		while(!(SysTick->CTRL & (1U<<16))){}
	}
	SysTick->CTRL = 0;
}
