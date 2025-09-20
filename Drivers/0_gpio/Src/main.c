#include "gpio.h"

int main(){
	led_init();
	while(1){
		led_toggle();
		for (int i = 0; i < 100000; i++){};
	}
}
