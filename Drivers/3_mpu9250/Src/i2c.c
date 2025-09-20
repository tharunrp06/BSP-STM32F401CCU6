#include "i2c.h"

void i2c1_init(void){
	RCC->AHB1ENR |= (1U<<1);//Clk for GPIOB
	GPIOB->MODER |= (1U<<15) | (1U<<13);
	GPIOB->MODER &= ~((1U<<14)|(1U<<12));//GPIOB 6,7 AF
	GPIOB->AFR[0] |= (1U<<26) | (1U<<30);
	GPIOB->AFR[0] &= ~((1U<<24)|(1U<<25)|(1U<<27)|(1U<<28)|(1U<<29)|(1U<<31));//AF4
	GPIOB->OTYPER |= (1U<<6) | (1U<<7); //Open drain config to avoid short circuit
	GPIOB->PUPDR |= (1U<<12) | (1U<<14);
	GPIOB->PUPDR &= ~((1U<<13)|(1U<<15)); //Pull up cnfig
	RCC->APB1ENR |= (1U<<21); // CLk for I2C1
	I2C1->CR1 |= (1U<<15); //SOftware reset
	I2C1->CR1 &= ~(1U<<15);//Remove swrst
	I2C1->CCR = 80;//(fclk/(2*fi2c))
	I2C1->TRISE = 17;//(risetime(max)(1us for standard mode)/timeperiodclk)+1
	I2C1->CR2 |= 16; // Periph clck freq
	I2C1->CR1 |= (1U<<0); //Periph enable
}

void i2c1_read(char saddr,char maddr, uint8_t* data){
	int volatile tmp;
	while((I2C1->SR2 & (1U<<1))){}//Stay in the loop while busy
	I2C1->CR1 |= (1U<<8); //Start generation
	while(!(I2C1->SR1 & (1U<<0))){}//Check whether start is generated
	I2C1->DR = saddr<<1; //Send slave address as write
	while(!(I2C1->SR1 & (1U<<1))){} // Check whether address is set
	tmp = I2C1->SR2; //Clear address bit by reading sr2(it happens coz it is mentioned in ref manual)
	I2C1->DR = maddr;//Send the message address
	while(!(I2C1->SR1 & (1U<<7))){}//Check whether the txe is 0 or 1
	I2C1->CR1 |= (1U<<8); //Start generation again to receive data
	while(!(I2C1->SR1 & (1U<<0))){}//Check whether start is generated
	I2C1->DR = (saddr<<1) | (1U<<0); // Send the Slave address as read
	while(!(I2C1->SR1 & (1U<<1))){}//Check whether the address is set
	tmp = I2C1->SR2; // Same clearing the address bit
	I2C1->CR1 &= ~(1U<<10);//Disable acknowledge or else the I2C will think more data is yet to come
	I2C1->CR1 |= (1U<<9);//Generate stop bit
	while(!(I2C1->SR1 & (1U<<6))){}//Check whether all data is received
	*data++ = (uint8_t)I2C1->DR;//Store the data
}

void i2c1_burst_read(char saddr, char maddr, int n, uint8_t* data){
	int volatile tmp;
	while(I2C1->SR2 & (1U<<1)){}
	I2C1->CR1 |= (1U<<8);
	while (!(I2C1->SR1 & (1U<<0))){}
	I2C1->DR = saddr<<1;
	while (!(I2C1->SR1 & (1U<<1))){}
	tmp = I2C1->SR2;
	I2C1->DR = maddr;
	while (!(I2C1->SR1 & (1U<<7))){}
	I2C1->CR1 |= (1U<<8);
	while (!(I2C1->SR1 & (1U<<0))){}
	I2C1->DR = saddr<<1 | 1;
	while (!(I2C1->SR1 & (1U<<1))){}
	I2C1->CR1 |= (1U<<10);//ACK must be enable before clearing the address or else it will consider itself as nack
	tmp = I2C1->SR2;
	while(n>0){									//If  n>0 keep on receiving the data
		if (n==1){
			I2C1->CR1 &= ~(1U<<10);
			I2C1->CR1 |= (1U<<9);
			while (!(I2C1->SR1 & (1U<<6))){}
			*data++ = I2C1->DR;
			break;
		}
		while(!(I2C1->SR1 & (1U<<6))){}
		*data++ = (uint8_t)I2C1->DR;
		n--;
	}
}

void i2c1_burst_write(char saddr, char maddr, int n, uint8_t* data){
	int volatile tmp;
	while(I2C1->SR2 & (1U<<1)){}
	I2C1->CR1 |= (1U<<8);
	while(!(I2C1->SR1 & (1U<<0))){}
	I2C1->DR = saddr<<1;
	while(!(I2C1->SR1 & (1U<<1))){}
	tmp = I2C1->SR2;
	I2C1->DR = maddr;//No restart is required as you are just using the same bus in the write mode and ACK is meaningful only when receiving
	while(!(I2C1->SR1 & I2C_SR1_TXE)){}
	for (int i = 0; i < n; i++){
		while(!(I2C1->SR1 & (1U<<7))){}
		I2C1->DR = *data++;					//Similarly here write the data
	}
	while(!(I2C1->SR1 & (1U<<2))){}
	I2C1->CR1 |= (1U<<9);
}

