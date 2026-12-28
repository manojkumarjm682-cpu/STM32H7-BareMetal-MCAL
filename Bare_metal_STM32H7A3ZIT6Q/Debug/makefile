################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Startup/subdir.mk
-include Src/subdir.mk
-include FreeRTOS/Src/subdir.mk
-include Drivers/UART_DRIVER/src/subdir.mk
-include Drivers/SPI_DRIVER/src/subdir.mk
-include Drivers/RCC_DRIVER/Src/subdir.mk
-include Drivers/GPIO_DRIVER/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := Bare_metal_STM32H7A3ZIT6Q
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
Bare_metal_STM32H7A3ZIT6Q.elf \

MAP_FILES += \
Bare_metal_STM32H7A3ZIT6Q.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
Bare_metal_STM32H7A3ZIT6Q.list \

OBJCOPY_HEX += \
Bare_metal_STM32H7A3ZIT6Q.hex \


# All Target
all: main-build

# Main-build Target
main-build: Bare_metal_STM32H7A3ZIT6Q.elf secondary-outputs

# Tool invocations
Bare_metal_STM32H7A3ZIT6Q.elf Bare_metal_STM32H7A3ZIT6Q.map: $(OBJS) $(USER_OBJS) /Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/STM32H7A3ZITXQ_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "Bare_metal_STM32H7A3ZIT6Q.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m7 -T"/Users/manoj/Desktop/STM32/STM32_H7/STM32H7-BareMetal-MCAL/Bare_metal_STM32H7A3ZIT6Q/STM32H7A3ZITXQ_FLASH.ld" --specs=nosys.specs -Wl,-Map="Bare_metal_STM32H7A3ZIT6Q.map" -Wl,--gc-sections -static --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

Bare_metal_STM32H7A3ZIT6Q.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "Bare_metal_STM32H7A3ZIT6Q.list"
	@echo 'Finished building: $@'
	@echo ' '

Bare_metal_STM32H7A3ZIT6Q.hex: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O ihex $(EXECUTABLES) "Bare_metal_STM32H7A3ZIT6Q.hex"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) Bare_metal_STM32H7A3ZIT6Q.elf Bare_metal_STM32H7A3ZIT6Q.hex Bare_metal_STM32H7A3ZIT6Q.list Bare_metal_STM32H7A3ZIT6Q.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_HEX)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
