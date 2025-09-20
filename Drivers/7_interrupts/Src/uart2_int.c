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

void uart2_int_init(void){
	RCC->AHB1ENR |= (1U<<0);
	GPIOA->MODER |= (1U<<5) | (1U<<7);
	GPIOA->MODER &= ~((1U<<4)|(1U<<6));
	GPIOA->AFR[0] |= (1U<<8) | (1U<<9) | (1U<<10) | (1U<<12) | (1U<<13) | (1U<<14);
	GPIOA->AFR[0] &= ~((1U<<11)|(1U<<15));
	RCC->APB1ENR |= (1U<<17);
	USART2->CR1 |= (1U<<5);//Enable Interrupt (RXnE)
	NVIC_EnableIRQ(USART2_IRQn);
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
