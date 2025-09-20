//This is only for UART. For I2C and DMA, DM.

#include "timers.h"

int timestamp = 0;

int main(){
	char msg[31] = "This is Tharun from CEG...";
	led_init();
	uart2_init();
	dma1_stream6_ch4_uart2_tx((uint32_t)&msg, (uint32_t)&USART2->DR,32);
	while(1){

	}
}

void dma_callback(void){
	led_toggle();
}

void DMA1_Stream6_IRQHandler(void){
	if (DMA1->HISR & (1U<<21)){
		DMA1->HIFCR |= (1U<<21);//For clearing flags we have to set the interrupt
		dma_callback();
	}
}
