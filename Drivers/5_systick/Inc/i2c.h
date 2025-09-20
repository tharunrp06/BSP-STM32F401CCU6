/*
 * i2c.h
 *
 *  Created on: Sep 14, 2025
 *      Author: Tharun
 */

#ifndef I2C_H_
#define I2C_H_

#include "uart.h"

void i2c1_init(void);
void i2c1_read(char saddr,char maddr, char* data);
void i2c1_burst_read(char saddr, char maddr, int n, char* data);
void i2c1_burst_write(char saddr, char maddr, int n, char* data);

#endif /* I2C_H_ */
