/**
 * @file main.c
 * @brief GPIO Driver Feature Validation
 */

#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

#include "stm32h7xx_gpio.h"
#include "stm32h7xx_rcc.h"
#include "STM32H7A3ZI.h"

/***************************************************************
 * TEST CASE SELECTION
 *
 * TEST1_PUSHPULL
 *   Feature:
 *     - GPIO Output Mode
 *     - Push-Pull Configuration
 *     - ODR Register Operation
 *     - LED Blink Test
 *
 * TEST2_OPENDRAIN
 *   Feature:
 *     - GPIO Output Mode
 *     - Open-Drain Configuration
 *     - External/Internal Pull-up Verification
 *
 * TEST3_INPUT_PULLUP
 *   Feature:
 *     - GPIO Input Mode
 *     - Internal Pull-up Resistor
 *     - IDR Register Reading
 *     - Button Polling
 *
 * TEST4_ALTERNATE_FUNCTION
 *   Feature:
 *     - Alternate Function Configuration
 *     - AFRL / AFRH Programming
 *     - Peripheral Pin Mapping
 *     - SPI / UART / I2C Interface
 *
 * TEST5_BUTTON_ISR
 *   Feature:
 *     - External Interrupt (EXTI)
 *     - SYSCFG EXTICR Mapping
 *     - NVIC Configuration
 *     - Interrupt Handling
 *     - ISR Execution
 *
 * TEST6_ANALOG_MODE
 *   Feature:
 *     - Analog Mode Configuration
 *     - ADC/DAC Pin Preparation
 ************************************************=***************/

#define SELECTED_TEST    TEST5_BUTTON_ISR

int main(void)
{
    /* Enable peripheral clocks */
    GPIOA_PCLK_EN();
    GPIOB_PCLK_EN();
    GPIOC_PCLK_EN();

    /* Required for EXTI tests */
    SYSCFG_PCLK_EN();

    /* Execute selected feature test */
    GPIO_TEST(SELECTED_TEST);

    vTaskStartScheduler();

    while(1);
}
