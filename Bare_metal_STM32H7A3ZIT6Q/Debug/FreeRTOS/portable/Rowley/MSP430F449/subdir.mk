################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/Rowley/MSP430F449/port.c 

OBJS += \
./FreeRTOS/portable/Rowley/MSP430F449/port.o 

C_DEPS += \
./FreeRTOS/portable/Rowley/MSP430F449/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/Rowley/MSP430F449/%.o FreeRTOS/portable/Rowley/MSP430F449/%.su FreeRTOS/portable/Rowley/MSP430F449/%.cyclo: ../FreeRTOS/portable/Rowley/MSP430F449/%.c FreeRTOS/portable/Rowley/MSP430F449/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-Rowley-2f-MSP430F449

clean-FreeRTOS-2f-portable-2f-Rowley-2f-MSP430F449:
	-$(RM) ./FreeRTOS/portable/Rowley/MSP430F449/port.cyclo ./FreeRTOS/portable/Rowley/MSP430F449/port.d ./FreeRTOS/portable/Rowley/MSP430F449/port.o ./FreeRTOS/portable/Rowley/MSP430F449/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-Rowley-2f-MSP430F449

