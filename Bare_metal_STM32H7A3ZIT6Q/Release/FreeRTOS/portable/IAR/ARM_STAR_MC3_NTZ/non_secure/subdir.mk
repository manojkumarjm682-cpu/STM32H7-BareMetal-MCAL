################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/portasm.s 

C_SRCS += \
../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.S 

OBJS += \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.o \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.o \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/portasm.o 

S_DEPS += \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/portasm.d 

S_UPPER_DEPS += \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.d 

C_DEPS += \
./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.o: ../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.S FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"
FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.o FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.su FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.cyclo: ../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.c FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.o: ../FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/%.s FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_STAR_MC3_NTZ-2f-non_secure

clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_STAR_MC3_NTZ-2f-non_secure:
	-$(RM) ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.d ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/mpu_wrappers_v2_asm.o ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.cyclo ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.d ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.o ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/port.su ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/portasm.d ./FreeRTOS/portable/IAR/ARM_STAR_MC3_NTZ/non_secure/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_STAR_MC3_NTZ-2f-non_secure

