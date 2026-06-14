################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/IAR/V850ES/port.c 

OBJS += \
./FreeRTOS/portable/IAR/V850ES/port.o 

C_DEPS += \
./FreeRTOS/portable/IAR/V850ES/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/IAR/V850ES/%.o FreeRTOS/portable/IAR/V850ES/%.su FreeRTOS/portable/IAR/V850ES/%.cyclo: ../FreeRTOS/portable/IAR/V850ES/%.c FreeRTOS/portable/IAR/V850ES/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-IAR-2f-V850ES

clean-FreeRTOS-2f-portable-2f-IAR-2f-V850ES:
	-$(RM) ./FreeRTOS/portable/IAR/V850ES/port.cyclo ./FreeRTOS/portable/IAR/V850ES/port.d ./FreeRTOS/portable/IAR/V850ES/port.o ./FreeRTOS/portable/IAR/V850ES/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-IAR-2f-V850ES

