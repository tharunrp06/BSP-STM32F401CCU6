#include "spi.h"

void spi1_init(void){
	RCC->AHB1ENR |= (1U<<0);//Enable Clock
	GPIOA->MODER |= (1U<<15) | (1U<<13) | (1U<<11) | (1U<<18);//Set for alternate function
	GPIOA->MODER &= ~((1U<<14) | (1U<<12) | (1U<<10) | (1U<<19));
	GPIOA->AFR[0] |= (1U<<20) | (1U<<22) |(1U<<24) |(1U<<26) |(1U<<28) |(1U<<30);//Set AF
	GPIOA->AFR[0] &= ~((1U<<21) | (1U<<23) |(1U<<25) |(1U<<27) |(1U<<29) |(1U<<31));
	RCC->APB2ENR |= (1U<<12); //Enable Clock for SPI module
	SPI1->CR1 |= (1U<<0) |(1U<<1) |(1U<<2) |(1U<<3) |(1U<<8) |(1U<<9);//Setup bits
	SPI1->CR1 &= ~((1U<<4) |(1U<<5) |(1U<<7) |(1U<<10) |(1U<<11));
	SPI1->CR1 |= (1U<<6);
}

void spi1_write(uint8_t *data, uint8_t size){
	int tmp;
	int i = 0;
	while(i<size){
		while(!(SPI1->SR & (1U<<1))){}
		SPI1->DR = (*data++) & 0xFF;
		i++;
	}
	while(!(SPI1->SR & (1U<<1))){}//Check for TXE
	while(!(SPI1->SR & (1U<<7))){}//Check for busy
	tmp = SPI1->DR;//Clear OVR bit in SR
	tmp = SPI1->SR;//Clear OVR bit in SR
}

void spi1_read(uint8_t *data, uint8_t size){
	while(size){
		while(!(SPI1->SR & (1U<<0))){}
		*data++ = SPI1->DR;
		size--;
	}
}

void spi1_cs_enable(void){
	GPIOA->ODR &= ~(1U<<9);
}

void spi1_cs_disable(void){
	GPIOA->ODR |= (1U<<9);
}
