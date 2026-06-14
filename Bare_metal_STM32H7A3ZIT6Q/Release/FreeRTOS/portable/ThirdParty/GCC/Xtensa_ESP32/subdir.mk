################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.c \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.c \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.c \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.c \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.c \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.c 

S_UPPER_SRCS += \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/portasm.S \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_context.S \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_loadstore_handler.S \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vector_defaults.S \
../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vectors.S 

OBJS += \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/portasm.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_context.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_loadstore_handler.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vector_defaults.o \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vectors.o 

S_UPPER_DEPS += \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/portasm.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_context.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_loadstore_handler.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vector_defaults.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vectors.d 

C_DEPS += \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.d \
./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.d 


# Each subdirectory must supply rules for building sources it contributes
FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.o FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.su FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.cyclo: ../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.c FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DSTM32 -DSTM32H7SINGLE -DSTM32H7 -DSTM32H7A3ZITxQ -c -I../Inc -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.o: ../FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/%.S FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -c -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/include" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/Inc" -I"/Users/manoj/STM32CubeIDE/workspace_STM32H7/Bare_metal_STM32H7A3ZIT6Q/FreeRTOS/portable/GCC/ARM_CM7/r0p1" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-Xtensa_ESP32

clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-Xtensa_ESP32:
	-$(RM) ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/FreeRTOS-openocd.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_common.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/port_systick.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/portasm.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/portasm.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_context.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_context.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_init.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_loadstore_handler.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_loadstore_handler.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.cyclo ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_overlay_os_hook.su ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vector_defaults.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vector_defaults.o ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vectors.d ./FreeRTOS/portable/ThirdParty/GCC/Xtensa_ESP32/xtensa_vectors.o

.PHONY: clean-FreeRTOS-2f-portable-2f-ThirdParty-2f-GCC-2f-Xtensa_ESP32

