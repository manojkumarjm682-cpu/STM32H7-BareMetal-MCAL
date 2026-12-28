################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Startup/startup_stm32h7a3zitxq.s 

OBJS += \
./Startup/startup_stm32h7a3zitxq.o 

S_DEPS += \
./Startup/startup_stm32h7a3zitxq.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/%.o: ../Startup/%.s Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_stm32h7a3zitxq.d ./Startup/startup_stm32h7a3zitxq.o

.PHONY: clean-Startup

