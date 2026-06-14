################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_support.s 

C_SRCS += \
../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.c \
../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.c \
../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.c 

OBJS += \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.o \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_support.o \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.o \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.o 

S_DEPS += \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_support.d 

C_DEPS += \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.d \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.d \
./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.o FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.su FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.cyclo: ../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.c FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.o: ../FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/%.s FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-ARC_EM_HS

clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-ARC_EM_HS:
	-$(RM) ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.cyclo ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.d ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.o ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_freertos_exceptions.su ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_support.d ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/arc_support.o ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.cyclo ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.d ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.o ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/freertos_tls.su ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.cyclo ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.d ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.o ./FreeRTOS/portable/ThirdParty/GCC/ARC_EM_HS/port.su

.PHONY: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-ARC_EM_HS

