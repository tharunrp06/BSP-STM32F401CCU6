/*
 * timers.h
 *
 *  Created on: Sep 17, 2025
 *      Author: Tharun
 */

#ifndef TIMERS_H_
#define TIMERS_H_

#include "systick.h"

void tim1_1hz_init(void);
void tim2_pa0_output_compare(void);
void tim3_pa6_input_capture(void);

#endif /* TIMERS_H_ */
