#include "adc.h"

int main(){
	uart2_init();
	adc_init();
	adc_start_conversion();
	int sensorval;
	while(1){
		sensorval = adc_read();
		printf("The sensor read value is %d", sensorval);
		for (int i = 0; i < 100000; i++){}
	}
}
