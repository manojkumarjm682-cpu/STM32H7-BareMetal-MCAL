################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/IAR/ARM_CM7/r0p1/portasm.s 

C_SRCS += \
../FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.c 

OBJS += \
./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.o \
./FreeRTOS/portable/IAR/ARM_CM7/r0p1/portasm.o 

S_DEPS += \
./FreeRTOS/portable/IAR/ARM_CM7/r0p1/portasm.d 

C_DEPS += \
./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.o FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.su FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.cyclo: ../FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.c FreeRTOS/portable/IAR/ARM_CM7/r0p1/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.o: ../FreeRTOS/portable/IAR/ARM_CM7/r0p1/%.s FreeRTOS/portable/IAR/ARM_CM7/r0p1/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_CM7-2f-r0p1

clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_CM7-2f-r0p1:
	-$(RM) ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.cyclo ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.d ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.o ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/port.su ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/portasm.d ./FreeRTOS/portable/IAR/ARM_CM7/r0p1/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-IAR-2f-ARM_CM7-2f-r0p1

