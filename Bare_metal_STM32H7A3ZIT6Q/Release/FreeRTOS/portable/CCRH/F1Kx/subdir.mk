################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/CCRH/F1Kx/portasm.s 

C_SRCS += \
../FreeRTOS/portable/CCRH/F1Kx/port.c 

OBJS += \
./FreeRTOS/portable/CCRH/F1Kx/port.o \
./FreeRTOS/portable/CCRH/F1Kx/portasm.o 

S_DEPS += \
./FreeRTOS/portable/CCRH/F1Kx/portasm.d 

C_DEPS += \
./FreeRTOS/portable/CCRH/F1Kx/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/CCRH/F1Kx/%.o FreeRTOS/portable/CCRH/F1Kx/%.su FreeRTOS/portable/CCRH/F1Kx/%.cyclo: ../FreeRTOS/portable/CCRH/F1Kx/%.c FreeRTOS/portable/CCRH/F1Kx/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/CCRH/F1Kx/%.o: ../FreeRTOS/portable/CCRH/F1Kx/%.s FreeRTOS/portable/CCRH/F1Kx/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-CCRH-2f-F1Kx

clean-FreeRTOS-2f-portable-2f-CCRH-2f-F1Kx:
	-$(RM) ./FreeRTOS/portable/CCRH/F1Kx/port.cyclo ./FreeRTOS/portable/CCRH/F1Kx/port.d ./FreeRTOS/portable/CCRH/F1Kx/port.o ./FreeRTOS/portable/CCRH/F1Kx/port.su ./FreeRTOS/portable/CCRH/F1Kx/portasm.d ./FreeRTOS/portable/CCRH/F1Kx/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-CCRH-2f-F1Kx

