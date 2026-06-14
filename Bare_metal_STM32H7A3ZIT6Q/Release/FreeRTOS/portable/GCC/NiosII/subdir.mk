################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/NiosII/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/GCC/NiosII/port_asm.S 

OBJS += \
./FreeRTOS/portable/GCC/NiosII/port.o \
./FreeRTOS/portable/GCC/NiosII/port_asm.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/GCC/NiosII/port_asm.d 

C_DEPS += \
./FreeRTOS/portable/GCC/NiosII/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/NiosII/%.o FreeRTOS/portable/GCC/NiosII/%.su FreeRTOS/portable/GCC/NiosII/%.cyclo: ../FreeRTOS/portable/GCC/NiosII/%.c FreeRTOS/portable/GCC/NiosII/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/GCC/NiosII/%.o: ../FreeRTOS/portable/GCC/NiosII/%.S FreeRTOS/portable/GCC/NiosII/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-NiosII

clean-FreeRTOS-2f-portable-2f-GCC-2f-NiosII:
	-$(RM) ./FreeRTOS/portable/GCC/NiosII/port.cyclo ./FreeRTOS/portable/GCC/NiosII/port.d ./FreeRTOS/portable/GCC/NiosII/port.o ./FreeRTOS/portable/GCC/NiosII/port.su ./FreeRTOS/portable/GCC/NiosII/port_asm.d ./FreeRTOS/portable/GCC/NiosII/port_asm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-NiosII

