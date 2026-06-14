################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.c \
../FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.c 

OBJS += \
./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.o 

C_DEPS += \
./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.d \
./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/RVDS/ARM_CM4_MPU/%.o FreeRTOS/portable/RVDS/ARM_CM4_MPU/%.su FreeRTOS/portable/RVDS/ARM_CM4_MPU/%.cyclo: ../FreeRTOS/portable/RVDS/ARM_CM4_MPU/%.c FreeRTOS/portable/RVDS/ARM_CM4_MPU/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CM4_MPU

clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CM4_MPU:
	-$(RM) ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.cyclo ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/mpu_wrappers_v2_asm.su ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.cyclo ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.d ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.o ./FreeRTOS/portable/RVDS/ARM_CM4_MPU/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CM4_MPU

