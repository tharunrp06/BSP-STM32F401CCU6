/*
 * mpu9250.h
 *
 *  Created on: Sep 14, 2025
 *      Author: Tharun
 */

#ifndef MPU9250_H_
#define MPU9250_H_

#include "i2c.h"

#define SLAVE_ADDR			(0x68)
#define REG_ADDR			(0x75)
#define ACC_CONFIG			(0x1C)
#define ACC_VALUES			(0x3B)
#define GYR_VALUES			(0x43)
#define MAG_ADDRESS			(0x0C)
#define MAG_VALUES			(0x03)
#define INT_PIN_CNFG		(0X37)
#define USER_CTRL			(0x6A)

#define FOUR_G				4


#endif /* MPU9250_H_ */
