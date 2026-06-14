################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.c \
../FreeRTOS/portable/GCC/ARM_CR82/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/GCC/ARM_CR82/portASM.S 

OBJS += \
./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/GCC/ARM_CR82/port.o \
./FreeRTOS/portable/GCC/ARM_CR82/portASM.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/GCC/ARM_CR82/portASM.d 

C_DEPS += \
./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.d \
./FreeRTOS/portable/GCC/ARM_CR82/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/ARM_CR82/%.o FreeRTOS/portable/GCC/ARM_CR82/%.su FreeRTOS/portable/GCC/ARM_CR82/%.cyclo: ../FreeRTOS/portable/GCC/ARM_CR82/%.c FreeRTOS/portable/GCC/ARM_CR82/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/GCC/ARM_CR82/%.o: ../FreeRTOS/portable/GCC/ARM_CR82/%.S FreeRTOS/portable/GCC/ARM_CR82/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CR82

clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CR82:
	-$(RM) ./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.cyclo ./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/GCC/ARM_CR82/mpu_wrappers_v2_asm.su ./FreeRTOS/portable/GCC/ARM_CR82/port.cyclo ./FreeRTOS/portable/GCC/ARM_CR82/port.d ./FreeRTOS/portable/GCC/ARM_CR82/port.o ./FreeRTOS/portable/GCC/ARM_CR82/port.su ./FreeRTOS/portable/GCC/ARM_CR82/portASM.d ./FreeRTOS/portable/GCC/ARM_CR82/portASM.o

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CR82

