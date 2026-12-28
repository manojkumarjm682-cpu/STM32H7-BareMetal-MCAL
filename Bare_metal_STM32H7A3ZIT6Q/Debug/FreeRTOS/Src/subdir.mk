################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/Src/heap_4.c \
../FreeRTOS/Src/list.c \
../FreeRTOS/Src/port.c \
../FreeRTOS/Src/queue.c \
../FreeRTOS/Src/tasks.c \
../FreeRTOS/Src/timers.c 

OBJS += \
./FreeRTOS/Src/heap_4.o \
./FreeRTOS/Src/list.o \
./FreeRTOS/Src/port.o \
./FreeRTOS/Src/queue.o \
./FreeRTOS/Src/tasks.o \
./FreeRTOS/Src/timers.o 

C_DEPS += \
./FreeRTOS/Src/heap_4.d \
./FreeRTOS/Src/list.d \
./FreeRTOS/Src/port.d \
./FreeRTOS/Src/queue.d \
./FreeRTOS/Src/tasks.d \
./FreeRTOS/Src/timers.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/Src/%.o FreeRTOS/Src/%.su FreeRTOS/Src/%.cyclo: ../FreeRTOS/Src/%.c FreeRTOS/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/SPI_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/GPIO_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/RCC_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-Src

clean-FreeRTOS-2f-Src:
	-$(RM) ./FreeRTOS/Src/heap_4.cyclo ./FreeRTOS/Src/heap_4.d ./FreeRTOS/Src/heap_4.o ./FreeRTOS/Src/heap_4.su ./FreeRTOS/Src/list.cyclo ./FreeRTOS/Src/list.d ./FreeRTOS/Src/list.o ./FreeRTOS/Src/list.su ./FreeRTOS/Src/port.cyclo ./FreeRTOS/Src/port.d ./FreeRTOS/Src/port.o ./FreeRTOS/Src/port.su ./FreeRTOS/Src/queue.cyclo ./FreeRTOS/Src/queue.d ./FreeRTOS/Src/queue.o ./FreeRTOS/Src/queue.su ./FreeRTOS/Src/tasks.cyclo ./FreeRTOS/Src/tasks.d ./FreeRTOS/Src/tasks.o ./FreeRTOS/Src/tasks.su ./FreeRTOS/Src/timers.cyclo ./FreeRTOS/Src/timers.d ./FreeRTOS/Src/timers.o ./FreeRTOS/Src/timers.su

.PHONY: clean-FreeRTOS-2f-Src

