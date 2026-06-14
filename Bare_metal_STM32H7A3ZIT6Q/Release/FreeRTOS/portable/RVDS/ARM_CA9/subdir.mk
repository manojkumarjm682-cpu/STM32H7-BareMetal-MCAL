################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/RVDS/ARM_CA9/portASM.s 

C_SRCS += \
../FreeRTOS/portable/RVDS/ARM_CA9/port.c 

OBJS += \
./FreeRTOS/portable/RVDS/ARM_CA9/port.o \
./FreeRTOS/portable/RVDS/ARM_CA9/portASM.o 

S_DEPS += \
./FreeRTOS/portable/RVDS/ARM_CA9/portASM.d 

C_DEPS += \
./FreeRTOS/portable/RVDS/ARM_CA9/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/RVDS/ARM_CA9/%.o FreeRTOS/portable/RVDS/ARM_CA9/%.su FreeRTOS/portable/RVDS/ARM_CA9/%.cyclo: ../FreeRTOS/portable/RVDS/ARM_CA9/%.c FreeRTOS/portable/RVDS/ARM_CA9/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/RVDS/ARM_CA9/%.o: ../FreeRTOS/portable/RVDS/ARM_CA9/%.s FreeRTOS/portable/RVDS/ARM_CA9/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CA9

clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CA9:
	-$(RM) ./FreeRTOS/portable/RVDS/ARM_CA9/port.cyclo ./FreeRTOS/portable/RVDS/ARM_CA9/port.d ./FreeRTOS/portable/RVDS/ARM_CA9/port.o ./FreeRTOS/portable/RVDS/ARM_CA9/port.su ./FreeRTOS/portable/RVDS/ARM_CA9/portASM.d ./FreeRTOS/portable/RVDS/ARM_CA9/portASM.o

.PHONY: clean-FreeRTOS-2f-portable-2f-RVDS-2f-ARM_CA9

