/*
 * stm32h7xx_rcc.c
 *
 *  Created on: May 27, 2026
 *      Author: manoj
 */
#include"stm32h7xx_gpio.h"
#include"stm32h7xx_rcc.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stddef.h>


/*=========================================================
  LED TASKS
=========================================================*/

void LED1_Task(void *pvParameters)
{
    (void)pvParameters;
    while(1)
    {
      //  GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void LED2_Task(void *pvParameters)
{
    (void)pvParameters;
    while(1)
    {
       //GPIO_ToggleOutputPin(GPIOE, GPIO_PIN_1);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void LED3_Task(void *pvParameters)
{
    (void)pvParameters;
    while(1)
    {
       // GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_14);
        vTaskDelay(pdMS_TO_TICKS(4000));
    }
}


void Button_Task(void *pvParameters)
{
    (void)pvParameters;

    while(1)
    {
        uint8_t state = GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13);

        if(state == 0)
        {
            GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
        }
        else
        {
        	if(state == 1)
        	{
        	    //GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);

        	    while(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == 1);
        	}
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}



/*=========================================================
  GPIO CONFIGURATION LOOKUP FUNCTION

  Purpose:
    This function provides a centralized configuration lookup table for GPIO pins
    based on different operational test modes. It abstracts the GPIO setup logic,
    making it easier to switch between different GPIO configurations without
    modifying multiple parts of the code.

  Parameters:
    - testMode: An enumeration value specifying which GPIO configuration profile
                to apply (TEST1_PUSHPULL, TEST2_OPENDRAIN, etc.)
    - pConfig:  Pointer to a GPIO_ConfigMode_t structure that will be populated
                with the appropriate GPIO configuration settings (output type,
                pull-up/pull-down configuration)

  Return Value:
    None (void function)

  ┌─────────────────────────────────────────────────────────────────────────┐
  │ HARDWARE REGISTER REFERENCE - STM32H7 GPIO MODULE                       │
  ├─────────────────────────────────────────────────────────────────────────┤
  │                                                                           │
  │ 1. GPIO PORT OUTPUT TYPE REGISTER (GPIOx_OTYPER)                        │
  │    Address Offset: 0x04                                                  │
  │    Reset Value: 0x0000 0000                                              │
  │    Access: Read/Write                                                    │
  │                                                                           │
  │    Bit Layout:                                                           │
  │    ┌───────────────────────────────────────────────────────────────┐   │
  │    │ [31:16] Reserved                │ [15:0] OT[15:0]             │   │
  │    │         Must keep at 0x00       │ Output Type (each pin)       │   │
  │    └───────────────────────────────────────────────────────────────┘   │
  │                                                                           │
  │    OT[n] Bit Field (n = 0 to 15):                                        │
  │      0: Output push-pull (default, reset state)                          │
  │         - Pin actively driven to VDD (output=1) or GND (output=0)        │
  │         - High drive capability, low output impedance                    │
  │      1: Output open-drain                                                │
  │         - Pin connected to GND when output=1, floating when output=0     │
  │         - Requires external pull-up resistor                             │
  │         - Suitable for I2C, SMBus, wired-OR configurations               │
  │                                                                           │
  │    Usage Example (Pin 5):                                                │
  │      GPIOx->OTYPER &= ~(1 << 5);       // Set push-pull (0)             │
  │      GPIOx->OTYPER |= (1 << 5);        // Set open-drain (1)            │
  │                                                                           │
  ├─────────────────────────────────────────────────────────────────────────┤
  │                                                                           │
  │ 2. GPIO PORT PULL-UP/PULL-DOWN REGISTER (GPIOx_PUPDR)                   │
  │    Address Offset: 0x0C                                                  │
  │    Reset Value: 0x6400 0000 (Port A)                                    │
  │    Reset Value: 0x0000 0100 (Port B)                                    │
  │    Reset Value: 0x0000 0000 (Other ports)                               │
  │    Access: Read/Write                                                    │
  │                                                                           │
  │    Bit Layout:                                                           │
  │    ┌──────────────────────────────────────────────────────────────────┐ │
  │    │ Bit 31:30 │ Bit 29:28 │ ... │ Bit 3:2  │ Bit 1:0              │ │
  │    │ PUPDR15   │ PUPDR14   │ ... │ PUPDR1   │ PUPDR0               │ │
  │    │ [1:0]     │ [1:0]     │ ... │ [1:0]    │ [1:0]                │ │
  │    └──────────────────────────────────────────────────────────────────┘ │
  │                                                                           │
  │    PUPDR[n][1:0] Bit Field (n = 0 to 15) - 2 bits per pin:              │
  │      00: No pull-up, pull-down (floating, default)                       │
  │      01: Pull-up enabled (~40kΩ internal resistor to VDD)               │
  │      10: Pull-down enabled (~40kΩ internal resistor to GND)             │
  │      11: Reserved (do not use)                                           │
  │                                                                           │
  │    Usage Example (Pin 5):                                                │
  │      GPIOx->PUPDR &= ~(0x3 << (5*2));        // Clear bits [11:10]      │
  │      GPIOx->PUPDR |= (0x01 << (5*2));        // Set pull-up (01)        │
  │      GPIOx->PUPDR |= (0x02 << (5*2));        // Set pull-down (10)      │
  │                                                                           │
  ├─────────────────────────────────────────────────────────────────────────┤
  */

void GPIO_GetConfigByMode(uint8_t testMode, GPIO_ConfigMode_t *pConfig)
{
    switch(testMode)
    {
        case TEST1_PUSHPULL:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_PP; // GPIO port output type register (GPIOx_OSPEEDR)
            pConfig->GPIO_PullConfig = GPIO_NO_PUPD;   //  GPIO port pull-up/pull-down register (GPIOx_PUPDR)
            break;

        case TEST2_OPENDRAIN:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_OD;
            pConfig->GPIO_PullConfig = GPIO_NO_PUPD;
            break;

        case TEST3_OPENDRAIN_WITHPU:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_OD;
            pConfig->GPIO_PullConfig = GPIO_PIN_PU;
            break;

        case TEST4_BUTTON_INPUT:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_PP;
            pConfig->GPIO_PullConfig = GPIO_PIN_PD;
            break;

        /****************************************************
         * TEST 5 - BUTTON INTERRUPT (EXTI)
         ****************************************************/
        case TEST5_BUTTON_ISR:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_PP;
            pConfig->GPIO_PullConfig = GPIO_PIN_PD;
            break;
            /* Optional but recommended if your struct supports it */
            // pConfig->GPIO_PinMode = GPIO_MODE_IT_FT;

        default:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_PP;
            pConfig->GPIO_PullConfig = GPIO_NO_PUPD;
            break;
    }
}

/*=========================================================
  MAIN GPIO TEST FUNCTION
=========================================================*/

int GPIO_TEST(uint8_t testMode)
{
    GPIO_ConfigMode_t config;
    GPIO_GetConfigByMode(testMode, &config);

    GPIO_PeriClockControl(GPIOB, ENABLE);
    GPIO_PeriClockControl(GPIOE, ENABLE);
    GPIO_PeriClockControl(GPIOC, ENABLE);
    SYSCFG_PCLK_EN();// This i need to be enabled only when the Intrrupt configured */
        /* Configure Button PC13 */
if (testMode == TEST5_BUTTON_ISR)
{
	/****************************************************
	 * INTERRUPT MODE CONFIGURATION (EXTI)
	 ****************************************************/
	    /* Button PC13 */


	GPIO_Handle_t GPIOButton = {0};

	GPIOButton.pGPIOx = GPIOC;
	GPIOButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	GPIOButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
	GPIOButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD;
	GPIOButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_RT;
	GPIO_Init(&GPIOButton);

	/* LED PB0 */

	GPIO_Handle_t GPIOLed = {0};

	GPIOLed.pGPIOx = GPIOB;
	GPIOLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
	GPIOLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GPIOLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GPIOLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&GPIOLed);


        EXTI->CPUPR1 = (1U << 13);   // Clear pending flag
	    /* NVIC */

	    GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10, ENABLE);

	    GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, 15);

    }
    else if (testMode == TEST4_BUTTON_INPUT)
    {
    	if (testMode == TEST4_BUTTON_INPUT)
    	{
    	    // Configure button
    	    GPIO_Handle_t GPIOButton = {0};

    	    GPIOButton.pGPIOx = GPIOC;
    	    GPIOButton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
    	    GPIOButton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
    	    GPIOButton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD;

    	    GPIO_Init(&GPIOButton);

    	    // Configure LED PB0
    	    GPIO_Handle_t GPIOLed1 = {0};

    	    GPIOLed1.pGPIOx = GPIOB;
    	    GPIOLed1.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
    	    GPIOLed1.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    	    GPIOLed1.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    	    GPIOLed1.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    	    GPIO_Init(&GPIOLed1);

    	    xTaskCreate(Button_Task, "Button_Task", 512, NULL, 1, NULL);
    	}
    }
    else
    {
        /* LED output config */
        GPIO_Handle_t GPIOLed1;
        GPIOLed1.pGPIOx = GPIOB;
        GPIOLed1.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
        GPIOLed1.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
        GPIOLed1.GPIO_PinConfig.GPIO_PinOPType = config.GPIO_OutputType;
        GPIOLed1.GPIO_PinConfig.GPIO_PinPuPdControl = config.GPIO_PullConfig;
        GPIO_Init(&GPIOLed1);

        GPIO_Handle_t GPIOLed2;
        GPIOLed2.pGPIOx = GPIOE;
        GPIOLed2.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_1;
        GPIOLed2.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
        GPIOLed2.GPIO_PinConfig.GPIO_PinOPType = config.GPIO_OutputType;
        GPIOLed2.GPIO_PinConfig.GPIO_PinPuPdControl = config.GPIO_PullConfig;
        GPIO_Init(&GPIOLed2);

        GPIO_Handle_t GPIOLed3;
        GPIOLed3.pGPIOx = GPIOB;
        GPIOLed3.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_14;
        GPIOLed3.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
        GPIOLed3.GPIO_PinConfig.GPIO_PinOPType = config.GPIO_OutputType;
        GPIOLed3.GPIO_PinConfig.GPIO_PinPuPdControl = config.GPIO_PullConfig;
        GPIO_Init(&GPIOLed3);

        xTaskCreate(LED1_Task, "LED1", 512, NULL, 1, NULL);
        xTaskCreate(LED2_Task, "LED2", 512, NULL, 1, NULL);
        xTaskCreate(LED3_Task, "LED3", 512, NULL, 1, NULL);
    }

    vTaskStartScheduler();
    while(1);
    return 0;
}

// ...existing code... (GPIO_PeriClockControl, GPIO_Init, GPIO_DeInit, etc.)

uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx)
{
    if(pGPIOx == GPIOA)
    {
        return 0;
    }
    else if(pGPIOx == GPIOB)
    {
        return 1;
    }
    else if(pGPIOx == GPIOC)
    {
        return 2;
    }

    return 0;
}

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(IRQNumber <= 31)
        {
            *NVIC_ISER0 |= (1 << IRQNumber);
        }
        else if(IRQNumber < 64)
        {
            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
        }
        else if(IRQNumber < 96)
        {
            *NVIC_ISER2 |= (1 << (IRQNumber % 32));
        }
        else if(IRQNumber < 128)
        {
            *NVIC_ISER3 |= (1 << (IRQNumber % 32));
        }
    }
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber,
                            uint32_t IRQPriority)
{
    uint8_t iprx = IRQNumber / 4;

    uint8_t iprx_sec = IRQNumber % 4;

    uint8_t shift_amount =
            (8 * iprx_sec) +
            (8 - NO_PR_BITS_IMPLEMENTED);

    *(NVIC_PR_BASE_ADDR + iprx) |=
            (IRQPriority << shift_amount);
}

volatile uint32_t isr_count = 0;
volatile uint32_t pc13;
void EXTI15_10_IRQHandler(void)
{

    EXTI->CPUPR1 = (1U << 13);

    GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);
}

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    if(EnorDi == ENABLE)
    {
        if(pGPIOx == GPIOA)
            GPIOA_PCLK_EN();

        else if(pGPIOx == GPIOB)
            GPIOB_PCLK_EN();

        else if(pGPIOx == GPIOC)
            GPIOC_PCLK_EN();

        else if(pGPIOx == GPIOD)
            GPIOD_PCLK_EN();

        else if(pGPIOx == GPIOE)
            GPIOE_PCLK_EN();

        else if(pGPIOx == GPIOF)
            GPIOF_PCLK_EN();

        else if(pGPIOx == GPIOG)
            GPIOG_PCLK_EN();

        else if(pGPIOx == GPIOH)
            GPIOH_PCLK_EN();

        else if(pGPIOx == GPIOI)
            GPIOI_PCLK_EN();

        else if(pGPIOx == GPIOJ)
            GPIOJ_PCLK_EN();

        else if(pGPIOx == GPIOK)
            GPIOK_PCLK_EN();
    }
}
/*********************************************************************
 * @fn          - GPIO_Init
 *
 * @brief       - Initializes the selected GPIO pin.
 *
 * @param[in]   - pGPIOHandle : Pointer to GPIO handle structure.
 *
 * @return      - None
 *
 * @note        - Configures Mode, Speed, Pull-up/Pull-down,
 *                Output Type and Alternate Function.
 *
 *********************************************************************/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    uint32_t temp = 0U;

    /********************************************************
     * 1. MODE CONFIGURATION
     ********************************************************/
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
    {
        temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <<
               (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

        /* Clear existing mode */
        pGPIOHandle->pGPIOx->MODER &=
            ~(0x3U << (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

        /* Set new mode */
        pGPIOHandle->pGPIOx->MODER |= temp;
    }
    else
    {
        /* EXTI Configuration (Keep your existing EXTI code here) */

        pGPIOHandle->pGPIOx->MODER &=
            ~(0x3U << (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

        uint8_t pinNumber   = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;
        uint8_t exticrIndex = pinNumber / 4U;
        uint8_t exticrPos   = pinNumber % 4U;
        uint8_t portCode    = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

        SYSCFG->EXTICR[exticrIndex] &=
            ~(0xFU << (exticrPos * 4U));

        SYSCFG->EXTICR[exticrIndex] |=
            (portCode << (exticrPos * 4U));

        if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
        {
            EXTI->FTSR1 |= (1U << pinNumber);
            EXTI->RTSR1 &= ~(1U << pinNumber);
        }
        else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
        {
            EXTI->RTSR1 |= (1U << pinNumber);
            EXTI->FTSR1 &= ~(1U << pinNumber);
        }
        else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
        {
            EXTI->FTSR1 |= (1U << pinNumber);
            EXTI->RTSR1 |= (1U << pinNumber);
        }

        EXTI->CPUIMR1 |= (1U << pinNumber);

        GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, 15);
        GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10, ENABLE);
    }

    /********************************************************
     * 2. OUTPUT TYPE
     ********************************************************/
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType <<
           pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    pGPIOHandle->pGPIOx->OTYPER &=
        ~(1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

    pGPIOHandle->pGPIOx->OTYPER |= temp;

    /********************************************************
     * 3. OUTPUT SPEED
     ********************************************************/
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed <<
           (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->OSPEEDR &=
        ~(0x3U << (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->OSPEEDR |= temp;

    /********************************************************
     * 4. PULL-UP / PULL-DOWN
     ********************************************************/
    temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl <<
           (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->PUPDR &=
        ~(0x3U << (2U * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

    pGPIOHandle->pGPIOx->PUPDR |= temp;

    /********************************************************
     * 5. ALTERNATE FUNCTION CONFIGURATION
     ********************************************************/
    if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
    {
        uint32_t pin      = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;
        uint32_t regIndex = pin / 8U;
        uint32_t regPos   = (pin % 8U) * 4U;

        /* Clear existing AF */
        pGPIOHandle->pGPIOx->AFR[regIndex] &=
            ~(0xFU << regPos);

        /* Program AF */
        pGPIOHandle->pGPIOx->AFR[regIndex] |=
            ((uint32_t)pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << regPos);
    }
}
/*********************************************************************
 * @fn          - GPIO_DeInit
 *
 * @brief       - Resets the selected GPIO peripheral.
 *
 * @param[in]   - pGPIOx : GPIO peripheral base address.
 *
 * @return      - None
 *
 * @note        - Peripheral reset is performed through RCC.
 *
 *********************************************************************/
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    if(pGPIOx == GPIOA)
    {
        GPIOA_REG_RESET();
    }
    else if(pGPIOx == GPIOB)
    {
        GPIOB_REG_RESET();
    }
    else if(pGPIOx == GPIOC)
    {
        GPIOC_REG_RESET();
    }
    else if(pGPIOx == GPIOD)
    {
        GPIOD_REG_RESET();
    }
    else if(pGPIOx == GPIOE)
    {
        GPIOE_REG_RESET();
    }
    else if(pGPIOx == GPIOF)
    {
        GPIOF_REG_RESET();
    }
    else if(pGPIOx == GPIOG)
    {
        GPIOG_REG_RESET();
    }
    else if(pGPIOx == GPIOH)
    {
        GPIOH_REG_RESET();
    }
    else if(pGPIOx == GPIOI)
    {
        GPIOI_REG_RESET();
    }
    else if(pGPIOx == GPIOJ)
    {
        GPIOJ_REG_RESET();
    }
    else if(pGPIOx == GPIOK)
    {
        GPIOK_REG_RESET();
    }
}

/*********************************************************************
 * @fn          - GPIO_ReadFromInputPin
 *
 * @brief       - Reads the state of a GPIO input pin.
 *
 * @param[in]   - pGPIOx     : GPIO peripheral base address.
 * @param[in]   - PinNumber  : GPIO pin number.
 *
 * @return      - Pin state (0 or 1).
 *
 * @note        - None
 *
 *********************************************************************/
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,
                              uint8_t PinNumber)
{
    uint8_t value = 0U;

    value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x01U);

    return value;
}


/*********************************************************************
 * @fn          - GPIO_ReadFromInputPort
 *
 * @brief       - Reads the entire GPIO input port.
 *
 * @param[in]   - pGPIOx : GPIO peripheral base address.
 *
 * @return      - 16-bit port value.
 *
 * @note        - None
 *
 *********************************************************************/
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
    uint16_t value = 0U;

    value = (uint16_t)pGPIOx->IDR;

    return value;
}

/*********************************************************************
 * @fn          - GPIO_WriteToOutputPin
 *
 * @brief       - Writes a value to a GPIO output pin.
 *
 * @param[in]   - pGPIOx     : GPIO peripheral base address.
 * @param[in]   - PinNumber  : GPIO pin number.
 * @param[in]   - Value      : ENABLE or DISABLE.
 *
 * @return      - None
 *
 * @note        - None
 *
 *********************************************************************/
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value)
{
    if(Value == ENABLE)
    {
        pGPIOx->ODR |= (1U << PinNumber);
    }
    else
    {
        pGPIOx->ODR &= ~(1U << PinNumber);
    }
}

/*********************************************************************
 * @fn          - GPIO_WriteToOutputPort
 *
 * @brief       - Writes a value to the entire GPIO output port.
 *
 * @param[in]   - pGPIOx : GPIO peripheral base address.
 * @param[in]   - Value  : 16-bit data value.
 *
 * @return      - None
 *
 * @note        - None
 *
 *********************************************************************/
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,
                            uint16_t Value)
{
    pGPIOx->ODR = Value;
}

/*********************************************************************
 * @fn          - GPIO_ToggleOutputPin
 *
 * @brief       - Toggles the state of a GPIO output pin.
 *
 * @param[in]   - pGPIOx     : GPIO peripheral base address.
 * @param[in]   - PinNumber  : GPIO pin number.
 *
 * @return      - None
 *
 * @note        - None
 *
 *********************************************************************/
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,
                          uint8_t PinNumber)
{
    pGPIOx->ODR ^= (1U << PinNumber);
}

