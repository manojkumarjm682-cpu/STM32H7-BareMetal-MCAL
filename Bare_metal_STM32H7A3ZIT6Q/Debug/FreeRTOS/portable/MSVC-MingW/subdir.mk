################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/MSVC-MingW/port.c 

OBJS += \
./FreeRTOS/portable/MSVC-MingW/port.o 

C_DEPS += \
./FreeRTOS/portable/MSVC-MingW/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/MSVC-MingW/%.o FreeRTOS/portable/MSVC-MingW/%.su FreeRTOS/portable/MSVC-MingW/%.cyclo: ../FreeRTOS/portable/MSVC-MingW/%.c FreeRTOS/portable/MSVC-MingW/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-MSVC-2d-MingW

clean-FreeRTOS-2f-portable-2f-MSVC-2d-MingW:
	-$(RM) ./FreeRTOS/portable/MSVC-MingW/port.cyclo ./FreeRTOS/portable/MSVC-MingW/port.d ./FreeRTOS/portable/MSVC-MingW/port.o ./FreeRTOS/portable/MSVC-MingW/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-MSVC-2d-MingW

