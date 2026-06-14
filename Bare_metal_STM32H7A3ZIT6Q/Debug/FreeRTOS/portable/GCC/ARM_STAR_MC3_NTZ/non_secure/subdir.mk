################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.c \
../FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.c \
../FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.c 

OBJS += \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.o \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.o 

C_DEPS += \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.d \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.d \
./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/%.o FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/%.su FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/%.cyclo: ../FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/%.c FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_STAR_MC3_NTZ-2f-non_secure

clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_STAR_MC3_NTZ-2f-non_secure:
	-$(RM) ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.cyclo ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.su ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.cyclo ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.d ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.o ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/port.su ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.cyclo ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.d ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.o ./FreeRTOS/portable/GCC/ARM_STAR_MC3_NTZ/non_secure/portasm.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-ARM_STAR_MC3_NTZ-2f-non_secure

