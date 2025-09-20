/*
 * spi.h
 *
 *  Created on: Sep 15, 2025
 *      Author: Tharun
 */

#ifndef SPI_H_
#define SPI_H_

#include "i2c.h"

void spi1_init(void);
void spi1_write(uint8_t *data, uint8_t size);
void spi1_read(uint8_t *data, uint8_t size);
void spi1_cs_enable(void);
void spi1_cs_disable(void);

#endif /* SPI_H_ */
