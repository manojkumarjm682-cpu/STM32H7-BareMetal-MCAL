################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/MemMang/heap_1.c \
../FreeRTOS/portable/MemMang/heap_2.c \
../FreeRTOS/portable/MemMang/heap_3.c \
../FreeRTOS/portable/MemMang/heap_4.c \
../FreeRTOS/portable/MemMang/heap_5.c 

OBJS += \
./FreeRTOS/portable/MemMang/heap_1.o \
./FreeRTOS/portable/MemMang/heap_2.o \
./FreeRTOS/portable/MemMang/heap_3.o \
./FreeRTOS/portable/MemMang/heap_4.o \
./FreeRTOS/portable/MemMang/heap_5.o 

C_DEPS += \
./FreeRTOS/portable/MemMang/heap_1.d \
./FreeRTOS/portable/MemMang/heap_2.d \
./FreeRTOS/portable/MemMang/heap_3.d \
./FreeRTOS/portable/MemMang/heap_4.d \
./FreeRTOS/portable/MemMang/heap_5.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/MemMang/%.o FreeRTOS/portable/MemMang/%.su FreeRTOS/portable/MemMang/%.cyclo: ../FreeRTOS/portable/MemMang/%.c FreeRTOS/portable/MemMang/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-FreeRTOS-2f-portable-2f-MemMang

clean-FreeRTOS-2f-portable-2f-MemMang:
	-$(RM) ./FreeRTOS/portable/MemMang/heap_1.cyclo ./FreeRTOS/portable/MemMang/heap_1.d ./FreeRTOS/portable/MemMang/heap_1.o ./FreeRTOS/portable/MemMang/heap_1.su ./FreeRTOS/portable/MemMang/heap_2.cyclo ./FreeRTOS/portable/MemMang/heap_2.d ./FreeRTOS/portable/MemMang/heap_2.o ./FreeRTOS/portable/MemMang/heap_2.su ./FreeRTOS/portable/MemMang/heap_3.cyclo ./FreeRTOS/portable/MemMang/heap_3.d ./FreeRTOS/portable/MemMang/heap_3.o ./FreeRTOS/portable/MemMang/heap_3.su ./FreeRTOS/portable/MemMang/heap_4.cyclo ./FreeRTOS/portable/MemMang/heap_4.d ./FreeRTOS/portable/MemMang/heap_4.o ./FreeRTOS/portable/MemMang/heap_4.su ./FreeRTOS/portable/MemMang/heap_5.cyclo ./FreeRTOS/portable/MemMang/heap_5.d ./FreeRTOS/portable/MemMang/heap_5.o ./FreeRTOS/portable/MemMang/heap_5.su

.PHONY: clean-FreeRTOS-2f-portable-2f-MemMang

