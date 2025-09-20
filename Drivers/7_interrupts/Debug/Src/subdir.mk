################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/adc_int.c \
../Src/exti_interrupt.c \
../Src/gpio.c \
../Src/i2c.c \
../Src/main.c \
../Src/spi.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/systick_int.c \
../Src/timer_int.c \
../Src/uart2_int.c 

OBJS += \
./Src/adc_int.o \
./Src/exti_interrupt.o \
./Src/gpio.o \
./Src/i2c.o \
./Src/main.o \
./Src/spi.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/systick_int.o \
./Src/timer_int.o \
./Src/uart2_int.o 

C_DEPS += \
./Src/adc_int.d \
./Src/exti_interrupt.d \
./Src/gpio.d \
./Src/i2c.d \
./Src/main.d \
./Src/spi.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/systick_int.d \
./Src/timer_int.d \
./Src/uart2_int.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32F401CCUx -DSTM32 -DSTM32F4 -c -I../Inc -I"C:/Users/Administrator/Desktop/BSP/Chip Headers/Include" -I"C:/Users/Administrator/Desktop/BSP/Chip Headers/Device/ST/STM32F4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/adc_int.cyclo ./Src/adc_int.d ./Src/adc_int.o ./Src/adc_int.su ./Src/exti_interrupt.cyclo ./Src/exti_interrupt.d ./Src/exti_interrupt.o ./Src/exti_interrupt.su ./Src/gpio.cyclo ./Src/gpio.d ./Src/gpio.o ./Src/gpio.su ./Src/i2c.cyclo ./Src/i2c.d ./Src/i2c.o ./Src/i2c.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/spi.cyclo ./Src/spi.d ./Src/spi.o ./Src/spi.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/systick_int.cyclo ./Src/systick_int.d ./Src/systick_int.o ./Src/systick_int.su ./Src/timer_int.cyclo ./Src/timer_int.d ./Src/timer_int.o ./Src/timer_int.su ./Src/uart2_int.cyclo ./Src/uart2_int.d ./Src/uart2_int.o ./Src/uart2_int.su

.PHONY: clean-Src

