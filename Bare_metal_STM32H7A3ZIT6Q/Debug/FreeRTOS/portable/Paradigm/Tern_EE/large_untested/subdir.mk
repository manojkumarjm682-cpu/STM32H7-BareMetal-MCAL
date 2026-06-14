################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.c 

OBJS += \
./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.o 

C_DEPS += \
./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/Paradigm/Tern_EE/large_untested/%.o FreeRTOS/portable/Paradigm/Tern_EE/large_untested/%.su FreeRTOS/portable/Paradigm/Tern_EE/large_untested/%.cyclo: ../FreeRTOS/portable/Paradigm/Tern_EE/large_untested/%.c FreeRTOS/portable/Paradigm/Tern_EE/large_untested/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-Paradigm-2f-Tern_EE-2f-large_untested

clean-FreeRTOS-2f-portable-2f-Paradigm-2f-Tern_EE-2f-large_untested:
	-$(RM) ./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.cyclo ./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.d ./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.o ./FreeRTOS/portable/Paradigm/Tern_EE/large_untested/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-Paradigm-2f-Tern_EE-2f-large_untested

