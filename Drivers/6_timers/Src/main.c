#include "timers.h"
int timestamp = 0;

int main(){
	/*led_init();
	tim1_1hz_init();
	while(1){
		while(!(TIM1->SR & (1U<<0))){}
		TIM1->SR &= ~(1U<<0);
		led_toggle();
	}*/

	/*tim2_pa0_output_compare();
	tim3_pa6_input_capture();

	while(1){
		while(!(TIM3->SR & (1U<<1))){}

		timestamp = TIM3->CCR1;
	}*/

	tim2_pwm();
	while(1){}

}
