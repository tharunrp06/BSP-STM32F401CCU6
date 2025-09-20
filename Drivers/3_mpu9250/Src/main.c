
#include <stdio.h>
#include "mpu9250.h"

char data;

char fourg = FOUR_G;
char bypass_en = 0x02;
char user_ctrl;

uint8_t acc[6];
uint8_t gyr[6];
uint8_t mag[6];

uint16_t accf[3];
uint16_t gyrf[3];
uint16_t magf[3];

int main(void){
    uart2_init();
    i2c1_init();

    while(1){
        i2c1_read(SLAVE_ADDR, REG_ADDR, &data);  // WHO_AM_I
        i2c1_burst_write(SLAVE_ADDR, ACC_CONFIG, 1, &fourg );
        i2c1_burst_read(SLAVE_ADDR,ACC_VALUES,6,acc);
        i2c1_burst_read(SLAVE_ADDR,GYR_VALUES,6,gyr);
        /*i2c1_burst_read(SLAVE_ADDR,USER_CTRL,1,&user_ctrl);
        user_ctrl &= ~(1U<<5);
        i2c1_burst_write(SLAVE_ADDR,USER_CTRL,1,&user_ctrl);
        i2c1_burst_write(SLAVE_ADDR,INT_PIN_CNFG,1,&bypass_en);
        i2c1_burst_read(MAG_ADDRESS,MAG_VALUES,6,mag);*/
        printf("WHO_AM_I = 0x%02X\n", data);
        for(int i = 0; i < 6 ;i++){
        	accf[i/2] = acc[i+1]<<8 | acc[i];
    	}
        for(int i = 0; i < 6 ;i++){
			gyrf[i/2] = gyr[i+1]<<8 | gyr[i];
		}
        /*for(int i = 0; i < 6 ;i++){
			magf[i/2] = mag[i+1]<<8 | mag[i];
		}*/
        for(int i = 0; i < 3 ;i++){
			printf("%d\n",accf[i]);
			printf("%d\n",gyrf[i]);
			//printf("%d\n",magf[i]);
		}



        for(volatile int i=0;i<1000000;i++);  // delay
    }
}
