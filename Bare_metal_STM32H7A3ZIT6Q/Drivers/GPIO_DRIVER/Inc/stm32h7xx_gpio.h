#ifndef STM32H7XX_GPIO_H_
#define STM32H7XX_GPIO_H_

#include <stdint.h>
#include "stm32h7xx_rcc.h"

/******************************************************************
 * GPIO BASE ADDRESSES
 ******************************************************************/

#define PERIPH_BASE             0x40000000UL
#define D3_AHB1PERIPH_BASE      0x58020000UL

#define GPIOA_BASE              (D3_AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE              (D3_AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE              (D3_AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE              (D3_AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE              (D3_AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE              (D3_AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE              (D3_AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE              (D3_AHB1PERIPH_BASE + 0x1C00UL)
#define GPIOI_BASE              (D3_AHB1PERIPH_BASE + 0x2000UL)
#define GPIOJ_BASE              (D3_AHB1PERIPH_BASE + 0x2400UL)
#define GPIOK_BASE              (D3_AHB1PERIPH_BASE + 0x2800UL)

/******************************************************************
 * GPIO REGISTER DEFINITION
 ******************************************************************/

typedef struct
{
    volatile uint32_t MODER;       // 0x00
    volatile uint32_t OTYPER;      // 0x04
    volatile uint32_t OSPEEDR;     // 0x08
    volatile uint32_t PUPDR;       // 0x0C
    volatile uint32_t IDR;         // 0x10
    volatile uint32_t ODR;         // 0x14
    volatile uint32_t BSRR;        // 0x18
    volatile uint32_t LCKR;        // 0x1C
    volatile uint32_t AFR[2];      // 0x20,0x24
}GPIO_RegDef_t;

/******************************************************************
 * GPIO PERIPHERAL DEFINITIONS
 ******************************************************************/

#define GPIOA ((GPIO_RegDef_t*)GPIOA_BASE)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_BASE)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_BASE)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_BASE)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_BASE)
#define GPIOF ((GPIO_RegDef_t*)GPIOF_BASE)
#define GPIOG ((GPIO_RegDef_t*)GPIOG_BASE)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_BASE)
#define GPIOI ((GPIO_RegDef_t*)GPIOI_BASE)
#define GPIOJ ((GPIO_RegDef_t*)GPIOJ_BASE)
#define GPIOK ((GPIO_RegDef_t*)GPIOK_BASE)

/******************************************************************
 * ENABLE / DISABLE
 ******************************************************************/

#define ENABLE                  1
#define DISABLE                 0
#define GPIO_PIN_SET            ENABLE
#define GPIO_PIN_RESET          DISABLE
/******************************************************************
 * GPIO MODES
 ******************************************************************/

#define GPIO_MODE_INPUT         0
#define GPIO_MODE_OUTPUT        1
#define GPIO_MODE_ALTFN         2
#define GPIO_MODE_ANALOG        3

#define GPIO_MODE_IT_FT         4
#define GPIO_MODE_IT_RT         5
#define GPIO_MODE_IT_RFT        6
/******************************************************************
 * GPIO OUTPUT TYPES
 ******************************************************************/

#define GPIO_OP_TYPE_PP         0
#define GPIO_OP_TYPE_OD         1

/******************************************************************
 * GPIO SPEEDS
 ******************************************************************/

#define GPIO_SPEED_LOW          0
#define GPIO_SPEED_MEDIUM       1
#define GPIO_SPEED_HIGH         2
#define GPIO_SPEED_VERYHIGH     3

/* IRQ number used by EXTI15_10 */
#define IRQ_NO_EXTI15_10          40

/* NVIC priority bits used by this driver */
#define NO_PR_BITS_IMPLEMENTED    4U

/******************************************************************
 * GPIO PULL-UP / PULL-DOWN
 ******************************************************************/

#define GPIO_NO_PUPD            0
#define GPIO_PIN_PU             1
#define GPIO_PIN_PD             2

/******************************************************************
 * GPIO PIN NUMBERS
 ******************************************************************/

#define GPIO_PIN_0              0
#define GPIO_PIN_1              1
#define GPIO_PIN_2              2
#define GPIO_PIN_3              3
#define GPIO_PIN_4              4
#define GPIO_PIN_5              5
#define GPIO_PIN_6              6
#define GPIO_PIN_7              7
#define GPIO_PIN_8              8
#define GPIO_PIN_9              9
#define GPIO_PIN_10             10
#define GPIO_PIN_11             11
#define GPIO_PIN_12             12
#define GPIO_PIN_13             13
#define GPIO_PIN_14             14
#define GPIO_PIN_15             15

/******************************************************************
 * GPIO CONFIG STRUCTURE
 ******************************************************************/

typedef struct
{
    uint32_t GPIO_PinNumber;
    uint32_t GPIO_PinMode;
    uint32_t GPIO_PinSpeed;
    uint32_t GPIO_PinPuPdControl;
    uint32_t GPIO_PinOPType;
    uint32_t GPIO_PinAltFunMode;

}GPIO_PinConfig_t;

typedef struct
{
    GPIO_RegDef_t *pGPIOx;
    GPIO_PinConfig_t GPIO_PinConfig;

}GPIO_Handle_t;


// Configuration modes
#define TEST1_PUSHPULL            1
#define TEST2_OPENDRAIN           2
#define TEST3_OPENDRAIN_WITHPU    3
#define TEST4_BUTTON_INPUT        4
#define TEST5_BUTTON_ISR          5

// Add this before the existing function declarations

/******************************************************************************
 *                         GPIO Alternate Function Definitions
 ******************************************************************************/

#define GPIO_AF0      0U
#define GPIO_AF1      1U
#define GPIO_AF2      2U
#define GPIO_AF3      3U
#define GPIO_AF4      4U
#define GPIO_AF5      5U
#define GPIO_AF6      6U
#define GPIO_AF7      7U
#define GPIO_AF8      8U
#define GPIO_AF9      9U
#define GPIO_AF10     10U
#define GPIO_AF11     11U
#define GPIO_AF12     12U
#define GPIO_AF13     13U
#define GPIO_AF14     14U
#define GPIO_AF15     15U

typedef struct
{
    uint8_t GPIO_OutputType;
    uint8_t GPIO_PullConfig;
} GPIO_ConfigMode_t;

void GPIO_GetConfigByMode(uint8_t testMode, GPIO_ConfigMode_t *pConfig);
int GPIO_TEST(uint8_t testMode);

// ...existing code...
/******************************************************************
 * API PROTOTYPES
 ******************************************************************/

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,
                              uint8_t PinNumber);

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value);

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx,
                            uint16_t Value);

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,
                          uint8_t PinNumber);

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx);

#endif
