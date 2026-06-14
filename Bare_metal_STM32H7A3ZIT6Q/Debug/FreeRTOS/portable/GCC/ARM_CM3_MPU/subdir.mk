################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.c \
../FreeRTOS/portable/GCC/ARM_CM3_MPU/port.c 

OBJS += \
./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.o 

C_DEPS += \
./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.d \
./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/ARM_CM3_MPU/%.o FreeRTOS/portable/GCC/ARM_CM3_MPU/%.su FreeRTOS/portable/GCC/ARM_CM3_MPU/%.cyclo: ../FreeRTOS/portable/GCC/ARM_CM3_MPU/%.c FreeRTOS/portable/GCC/ARM_CM3_MPU/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM3_MPU

clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM3_MPU:
	-$(RM) ./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.cyclo ./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/GCC/ARM_CM3_MPU/mpu_wrappers_v2_asm.su ./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.cyclo ./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.d ./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.o ./FreeRTOS/portable/GCC/ARM_CM3_MPU/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_CM3_MPU

