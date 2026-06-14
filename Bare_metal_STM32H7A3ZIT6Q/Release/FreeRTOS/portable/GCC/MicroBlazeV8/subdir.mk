################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/MicroBlazeV8/port.c \
../FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/GCC/MicroBlazeV8/portasm.S 

OBJS += \
./FreeRTOS/portable/GCC/MicroBlazeV8/port.o \
./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.o \
./FreeRTOS/portable/GCC/MicroBlazeV8/portasm.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/GCC/MicroBlazeV8/portasm.d 

C_DEPS += \
./FreeRTOS/portable/GCC/MicroBlazeV8/port.d \
./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/MicroBlazeV8/%.o FreeRTOS/portable/GCC/MicroBlazeV8/%.su FreeRTOS/portable/GCC/MicroBlazeV8/%.cyclo: ../FreeRTOS/portable/GCC/MicroBlazeV8/%.c FreeRTOS/portable/GCC/MicroBlazeV8/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/GCC/MicroBlazeV8/%.o: ../FreeRTOS/portable/GCC/MicroBlazeV8/%.S FreeRTOS/portable/GCC/MicroBlazeV8/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-MicroBlazeV8

clean-FreeRTOS-2f-portable-2f-GCC-2f-MicroBlazeV8:
	-$(RM) ./FreeRTOS/portable/GCC/MicroBlazeV8/port.cyclo ./FreeRTOS/portable/GCC/MicroBlazeV8/port.d ./FreeRTOS/portable/GCC/MicroBlazeV8/port.o ./FreeRTOS/portable/GCC/MicroBlazeV8/port.su ./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.cyclo ./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.d ./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.o ./FreeRTOS/portable/GCC/MicroBlazeV8/port_exceptions.su ./FreeRTOS/portable/GCC/MicroBlazeV8/portasm.d ./FreeRTOS/portable/GCC/MicroBlazeV8/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-MicroBlazeV8

