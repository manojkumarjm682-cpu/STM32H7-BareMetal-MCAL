################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_PIC24.S \
../FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_dsPIC.S 

OBJS += \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.o \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_PIC24.o \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_dsPIC.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_PIC24.d \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_dsPIC.d 

C_DEPS += \
./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.o FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.su FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.cyclo: ../FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.c FreeRTOS/portable/MPLAB/PIC24_dsPIC/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.o: ../FreeRTOS/portable/MPLAB/PIC24_dsPIC/%.S FreeRTOS/portable/MPLAB/PIC24_dsPIC/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-MPLAB-2f-PIC24_dsPIC

clean-FreeRTOS-2f-portable-2f-MPLAB-2f-PIC24_dsPIC:
	-$(RM) ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.cyclo ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.d ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.o ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/port.su ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_PIC24.d ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_PIC24.o ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_dsPIC.d ./FreeRTOS/portable/MPLAB/PIC24_dsPIC/portasm_dsPIC.o

.PHONY: clean-FreeRTOS-2f-portable-2f-MPLAB-2f-PIC24_dsPIC

