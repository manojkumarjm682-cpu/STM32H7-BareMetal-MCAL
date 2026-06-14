################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/AVR32_UC3/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/GCC/AVR32_UC3/exception.S 

OBJS += \
./FreeRTOS/portable/GCC/AVR32_UC3/exception.o \
./FreeRTOS/portable/GCC/AVR32_UC3/port.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/GCC/AVR32_UC3/exception.d 

C_DEPS += \
./FreeRTOS/portable/GCC/AVR32_UC3/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/AVR32_UC3/%.o: ../FreeRTOS/portable/GCC/AVR32_UC3/%.S FreeRTOS/portable/GCC/AVR32_UC3/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"
FreeRTOS/portable/GCC/AVR32_UC3/%.o FreeRTOS/portable/GCC/AVR32_UC3/%.su FreeRTOS/portable/GCC/AVR32_UC3/%.cyclo: ../FreeRTOS/portable/GCC/AVR32_UC3/%.c FreeRTOS/portable/GCC/AVR32_UC3/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-AVR32_UC3

clean-FreeRTOS-2f-portable-2f-GCC-2f-AVR32_UC3:
	-$(RM) ./FreeRTOS/portable/GCC/AVR32_UC3/exception.d ./FreeRTOS/portable/GCC/AVR32_UC3/exception.o ./FreeRTOS/portable/GCC/AVR32_UC3/port.cyclo ./FreeRTOS/portable/GCC/AVR32_UC3/port.d ./FreeRTOS/portable/GCC/AVR32_UC3/port.o ./FreeRTOS/portable/GCC/AVR32_UC3/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-AVR32_UC3

