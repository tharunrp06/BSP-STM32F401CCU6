#include "uart.h"

#define SYS_CLK				16000000
#define BAUD_RATE			9600

int __io_putchar(int ch){
	uart2_write(ch);
	return ch;
}

int __io_getchar(void){
	return uart2_read();
}

void dma1_stream6_ch4_uart2_tx(uint32_t src, uint32_t dst, uint32_t len){
	RCC->AHB1ENR |= (1U<<21);//Enable clock for DMA
	DMA1_Stream6->CR = 0;//Clear the Config Reg
	while(DMA1_Stream6->CR & (1U<<0)){}//Wait for clear
	DMA1->HIFCR |= (1<<16);//Clear all the interrupts for Stream 6 by setting 1 in clear register
	DMA1->HIFCR |= (1<<18);
	DMA1->HIFCR |= (1<<19);
	DMA1->HIFCR |= (1<<20);
	DMA1->HIFCR |= (1<<21);
	DMA1->HIFCR |= (1<<22);
	DMA1_Stream6->PAR = dst;//Set the destination address in Periph Addr Reg
	DMA1_Stream6->M0AR = src;//Set the Source address in Mem 0 Addr Reg
	DMA1_Stream6->NDTR = len;//Define the length of the data
	DMA1_Stream6->FCR = 0;//Disable FIFO mode and
	DMA1_Stream6->CR |= (1U<<27);//Select Channel 4
	DMA1_Stream6->CR |= (1U<<10);//Set memory address increment
	DMA1_Stream6->CR |= (1U<<6);//Set Mem to Periph
	DMA1_Stream6->CR |= (1U<<4);//Set Transfer Complete Interrupt Enable
	DMA1_Stream6->CR |= (1U<<0);//Enable the DMA
	USART2->CR3 |= (1U<<7);//Enable DMA in USART
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);//Enable Interrupt in NVIC
}

void uart2_init(void){
	RCC->AHB1ENR |= (1U<<0);
	GPIOA->MODER |= (1U<<5) | (1U<<7);
	GPIOA->MODER &= ~((1U<<4)|(1U<<6));
	GPIOA->AFR[0] |= (1U<<8) | (1U<<9) | (1U<<10) | (1U<<12) | (1U<<13) | (1U<<14);
	GPIOA->AFR[0] &= ~((1U<<11)|(1U<<15));
	RCC->APB1ENR |= (1U<<17);
	USART2->CR1 |= (1U<<2) | (1U<<3);
	set_uart2_baud(SYS_CLK,BAUD_RATE);
	USART2->CR1 |= (1U<<13);
}

void uart2_write(int ch){
	while(!(USART2->SR & (1U<<7))){};
	USART2->DR = ch & 0xFF;
}

int uart2_read(void){
	while(!(USART2->SR & (1U<<5))){};
	return USART2->DR;
}

void set_uart2_baud(int periph_clock, int baud_rate){
	USART2->BRR = compute_uart2_baud(periph_clock,baud_rate);
}

int compute_uart2_baud(int periph_clock, int baud_rate){
	return (periph_clock+(baud_rate/2U))/baud_rate;
}

