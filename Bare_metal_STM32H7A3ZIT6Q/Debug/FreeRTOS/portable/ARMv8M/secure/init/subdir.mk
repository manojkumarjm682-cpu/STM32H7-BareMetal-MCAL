################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/ARMv8M/secure/init/secure_init.c 

OBJS += \
./FreeRTOS/portable/ARMv8M/secure/init/secure_init.o 

C_DEPS += \
./FreeRTOS/portable/ARMv8M/secure/init/secure_init.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/ARMv8M/secure/init/%.o FreeRTOS/portable/ARMv8M/secure/init/%.su FreeRTOS/portable/ARMv8M/secure/init/%.cyclo: ../FreeRTOS/portable/ARMv8M/secure/init/%.c FreeRTOS/portable/ARMv8M/secure/init/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-ARMv8M-2f-secure-2f-init

clean-FreeRTOS-2f-portable-2f-ARMv8M-2f-secure-2f-init:
	-$(RM) ./FreeRTOS/portable/ARMv8M/secure/init/secure_init.cyclo ./FreeRTOS/portable/ARMv8M/secure/init/secure_init.d ./FreeRTOS/portable/ARMv8M/secure/init/secure_init.o ./FreeRTOS/portable/ARMv8M/secure/init/secure_init.su

.PHONY: clean-FreeRTOS-2f-portable-2f-ARMv8M-2f-secure-2f-init

