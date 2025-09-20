/*
 * uart.h
 *
 *  Created on: Sep 13, 2025
 *      Author: Tharun
 */

#ifndef UART_H_
#define UART_H_

#include "gpio.h"
#include <stdlib.h>
#include <stdio.h>

void uart2_init(void);
void uart2_write(int ch);
int uart2_read(void);
void set_uart2_baud(int periph_clock, int baud_rate);
int compute_uart2_baud(int periph_clock, int baud_rate);

#endif /* UART_H_ */
