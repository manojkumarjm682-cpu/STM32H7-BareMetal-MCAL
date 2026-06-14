################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.c \
../FreeRTOS/portable/GCC/ARM_CM0/port.c \
../FreeRTOS/portable/GCC/ARM_CM0/portasm.c 

OBJS += \
./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/GCC/ARM_CM0/port.o \
./FreeRTOS/portable/GCC/ARM_CM0/portasm.o 

C_DEPS += \
./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.d \
./FreeRTOS/portable/GCC/ARM_CM0/port.d \
./FreeRTOS/portable/GCC/ARM_CM0/portasm.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/ARM_CM0/%.o FreeRTOS/portable/GCC/ARM_CM0/%.su FreeRTOS/portable/GCC/ARM_CM0/%.cyclo: ../FreeRTOS/portable/GCC/ARM_CM0/%.c FreeRTOS/portable/GCC/ARM_CM0/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM0

clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM0:
	-$(RM) ./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.cyclo ./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/GCC/ARM_CM0/mpu_wrappers_v2_asm.su ./FreeRTOS/portable/GCC/ARM_CM0/port.cyclo ./FreeRTOS/portable/GCC/ARM_CM0/port.d ./FreeRTOS/portable/GCC/ARM_CM0/port.o ./FreeRTOS/portable/GCC/ARM_CM0/port.su ./FreeRTOS/portable/GCC/ARM_CM0/portasm.cyclo ./FreeRTOS/portable/GCC/ARM_CM0/portasm.d ./FreeRTOS/portable/GCC/ARM_CM0/portasm.o ./FreeRTOS/portable/GCC/ARM_CM0/portasm.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM0

