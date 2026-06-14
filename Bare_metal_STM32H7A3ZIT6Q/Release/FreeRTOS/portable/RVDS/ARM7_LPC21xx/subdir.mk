################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/RVDS/ARM7_LPC21xx/portASM.s 

C_SRCS += \
../FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.c 

OBJS += \
./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.o \
./FreeRTOS/portable/RVDS/ARM7_LPC21xx/portASM.o 

S_DEPS += \
./FreeRTOS/portable/RVDS/ARM7_LPC21xx/portASM.d 

C_DEPS += \
./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.o FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.su FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.cyclo: ../FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.c FreeRTOS/portable/RVDS/ARM7_LPC21xx/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.o: ../FreeRTOS/portable/RVDS/ARM7_LPC21xx/%.s FreeRTOS/portable/RVDS/ARM7_LPC21xx/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM7_LPC21xx

clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM7_LPC21xx:
	-$(RM) ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.cyclo ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.d ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.o ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/port.su ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/portASM.d ./FreeRTOS/portable/RVDS/ARM7_LPC21xx/portASM.o

.PHONY: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM7_LPC21xx

