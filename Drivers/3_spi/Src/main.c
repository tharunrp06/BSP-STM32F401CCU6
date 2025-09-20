#include "uart.h"

int main(){
	uart2_init();
	while(1){
		printf("Hello this is Tharun...\r\n");
	}
}
