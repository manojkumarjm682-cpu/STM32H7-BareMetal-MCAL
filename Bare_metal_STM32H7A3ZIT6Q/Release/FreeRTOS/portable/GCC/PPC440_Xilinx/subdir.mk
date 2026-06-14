################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/GCC/PPC440_Xilinx/port.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/GCC/PPC440_Xilinx/portasm.S 

OBJS += \
./FreeRTOS/portable/GCC/PPC440_Xilinx/port.o \
./FreeRTOS/portable/GCC/PPC440_Xilinx/portasm.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/GCC/PPC440_Xilinx/portasm.d 

C_DEPS += \
./FreeRTOS/portable/GCC/PPC440_Xilinx/port.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/GCC/PPC440_Xilinx/%.o FreeRTOS/portable/GCC/PPC440_Xilinx/%.su FreeRTOS/portable/GCC/PPC440_Xilinx/%.cyclo: ../FreeRTOS/portable/GCC/PPC440_Xilinx/%.c FreeRTOS/portable/GCC/PPC440_Xilinx/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/GCC/PPC440_Xilinx/%.o: ../FreeRTOS/portable/GCC/PPC440_Xilinx/%.S FreeRTOS/portable/GCC/PPC440_Xilinx/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-GCC-2f-PPC440_Xilinx

clean-FreeRTOS-2f-portable-2f-GCC-2f-PPC440_Xilinx:
	-$(RM) ./FreeRTOS/portable/GCC/PPC440_Xilinx/port.cyclo ./FreeRTOS/portable/GCC/PPC440_Xilinx/port.d ./FreeRTOS/portable/GCC/PPC440_Xilinx/port.o ./FreeRTOS/portable/GCC/PPC440_Xilinx/port.su ./FreeRTOS/portable/GCC/PPC440_Xilinx/portasm.d ./FreeRTOS/portable/GCC/PPC440_Xilinx/portasm.o

.PHONY: clean-FreeRTOS-2f-portable-2f-GCC-2f-PPC440_Xilinx

