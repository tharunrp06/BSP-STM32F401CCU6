/*
 * adc.h
 *
 *  Created on: Sep 16, 2025
 *      Author: Tharun
 */

#ifndef ADC_H_
#define ADC_H_

#include "spi.h"

void adc_init(void);
void adc_start_conversion(void);
int adc_read(void);

#endif /* ADC_H_ */
