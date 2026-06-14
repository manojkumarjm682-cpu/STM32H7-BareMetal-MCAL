################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/ThirdParty/GCC/RP2040/port.c 

OBJS += \
./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.o 

C_DEPS += \
./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/ThirdParty/GCC/RP2040/%.o FreeRTOS/portable/ThirdParty/GCC/RP2040/%.su FreeRTOS/portable/ThirdParty/GCC/RP2040/%.cyclo: ../FreeRTOS/portable/ThirdParty/GCC/RP2040/%.c FreeRTOS/portable/ThirdParty/GCC/RP2040/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-RP2040

clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-RP2040:
	-$(RM) ./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.cyclo ./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.d ./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.o ./FreeRTOS/portable/ThirdParty/GCC/RP2040/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-RP2040

