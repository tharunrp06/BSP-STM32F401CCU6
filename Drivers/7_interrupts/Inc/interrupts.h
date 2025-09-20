/*
 * interrupts.h
 *
 *  Created on: Sep 19, 2025
 *      Author: Tharun
 */

#ifndef INTERRUPTS_H_
#define INTERRUPTS_H_

#include "timers.h"

void exti_pa0_interrupt(void);
void uart2_int_init(void);
void adc_int_init(void);
void systick_1hz_int(void);
void tim2_2hz_init(void);

#endif /* INTERRUPTS_H_ */
