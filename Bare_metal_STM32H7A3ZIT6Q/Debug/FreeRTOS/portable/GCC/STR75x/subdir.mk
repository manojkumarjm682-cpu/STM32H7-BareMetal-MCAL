################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/STR75x/port.c \
../FreeRTOS/portable/GCC/STR75x/portISR.c 

OBJS += \
./FreeRTOS/portable/GCC/STR75x/port.o \
./FreeRTOS/portable/GCC/STR75x/portISR.o 

C_DEPS += \
./FreeRTOS/portable/GCC/STR75x/port.d \
./FreeRTOS/portable/GCC/STR75x/portISR.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/STR75x/%.o FreeRTOS/portable/GCC/STR75x/%.su FreeRTOS/portable/GCC/STR75x/%.cyclo: ../FreeRTOS/portable/GCC/STR75x/%.c FreeRTOS/portable/GCC/STR75x/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-STR75x

clean-FreeRTOS-2f-portable-2f-GCC-2f-STR75x:
	-$(RM) ./FreeRTOS/portable/GCC/STR75x/port.cyclo ./FreeRTOS/portable/GCC/STR75x/port.d ./FreeRTOS/portable/GCC/STR75x/port.o ./FreeRTOS/portable/GCC/STR75x/port.su ./FreeRTOS/portable/GCC/STR75x/portISR.cyclo ./FreeRTOS/portable/GCC/STR75x/portISR.d ./FreeRTOS/portable/GCC/STR75x/portISR.o ./FreeRTOS/portable/GCC/STR75x/portISR.su

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-STR75x

