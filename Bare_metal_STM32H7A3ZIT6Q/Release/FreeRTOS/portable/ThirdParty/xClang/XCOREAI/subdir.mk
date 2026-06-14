################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/ThirdParty/xClang/XCOREAI/portasm.S 

OBJS += \
./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.o \
./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/portasm.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/portasm.d 

C_DEPS += \
./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.o FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.su FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.cyclo: ../FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.c FreeRTOS/portable/ThirdParty/xClang/XCOREAI/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.o: ../FreeRTOS/portable/ThirdParty/xClang/XCOREAI/%.S FreeRTOS/portable/ThirdParty/xClang/XCOREAI/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-xClang-2f-XCOREAI

clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-xClang-2f-XCOREAI:
	-$(RM) ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.cyclo ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.d ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.o ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/port.su ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/portasm.d ./FreeRTOS/portable/ThirdParty/xClang/XCOREAI/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-xClang-2f-XCOREAI

