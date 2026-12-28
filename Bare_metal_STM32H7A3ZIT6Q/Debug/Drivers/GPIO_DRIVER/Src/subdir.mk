################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.c 

OBJS += \
./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.o 

C_DEPS += \
./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/GPIO_DRIVER/Src/%.o Drivers/GPIO_DRIVER/Src/%.su Drivers/GPIO_DRIVER/Src/%.cyclo: ../Drivers/GPIO_DRIVER/Src/%.c Drivers/GPIO_DRIVER/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/SPI_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/UART_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/GPIO_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Drivers/RCC_DRIVER/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-GPIO_DRIVER-2f-Src

clean-Drivers-2f-GPIO_DRIVER-2f-Src:
	-$(RM) ./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.cyclo ./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.d ./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.o ./Drivers/GPIO_DRIVER/Src/stm32h7xx_gpio.su

.PHONY: clean-Drivers-2f-GPIO_DRIVER-2f-Src

