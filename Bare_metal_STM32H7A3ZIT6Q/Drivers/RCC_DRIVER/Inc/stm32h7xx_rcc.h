/*
 * stm32h7xx_rcc.h
 *
 *  Created on: May 27, 2026
 *      Author: manoj
 */

#ifndef STM32H7XX_RCC_H_
#define STM32H7XX_RCC_H_

#include <stdint.h>
#include "STM32H7A3ZI.h"
#include <stdint.h>
#include <stddef.h>

#ifndef RCC_DRIVER_H
#define RCC_DRIVER_H



/* RCC Base Address */
#define RCC_BASE_ADDRESS    (0x58024400UL)


typedef struct
{
    volatile uint32_t CR;              // 0x000
    volatile uint32_t HSICFGR;         // 0x004
    volatile uint32_t CRRCR;           // 0x008
    volatile uint32_t CSICFGR;         // 0x00C
    volatile uint32_t CFGR;            // 0x010
    volatile uint32_t RESERVED0;       // 0x014
    
    volatile uint32_t CDCFGR1;         // 0x018
    volatile uint32_t CDCFGR2;         // 0x01C
    volatile uint32_t SRDCFGR;         // 0x020
    volatile uint32_t RESERVED1;       // 0x024
    volatile uint32_t PLLCKSELR;       // 0x028
    volatile uint32_t PLLCFGR;         // 0x02C
    volatile uint32_t PLL1DIVR;        // 0x030
    volatile uint32_t PLL1FRACR;       // 0x034
    volatile uint32_t PLL2DIVR;        // 0x038
    volatile uint32_t PLL2FRACR;       // 0x03C
    volatile uint32_t PLL3DIVR;        // 0x040
    volatile uint32_t PLL3FRACR;       // 0x044
    volatile uint32_t RESERVED2;       // 0x048
    volatile uint32_t CDCCIPR;         // 0x04C

    volatile uint32_t CDCCIP1R;        // 0x050
    volatile uint32_t CDCCIP2R;        // 0x054
    volatile uint32_t SRDCCIPR;        // 0x058
    volatile uint32_t RESERVED3;       // 0x05C
    volatile uint32_t CIER;            // 0x060
    volatile uint32_t CIFR;            // 0x064
    volatile uint32_t CICR;            // 0x068
    volatile uint32_t RESERVED4;       // 0x06C
    volatile uint32_t BDCR;            // 0x070
    volatile uint32_t CSR;             // 0x074
    volatile uint32_t RESERVED5;       // 0x078
    volatile uint32_t AHB3RSTR;        // 0x07C
    
    volatile uint32_t AHB1RSTR;        // 0x080
    volatile uint32_t AHB2RSTR;        // 0x084
    volatile uint32_t AHB4RSTR;        // 0x088
    volatile uint32_t APB3RSTR;        // 0x08C
    volatile uint32_t APB1LRSTR;       // 0x090
    volatile uint32_t APB1HRSTR;       // 0x094
    volatile uint32_t APB2RSTR;        // 0x098
    volatile uint32_t APB4RSTR;        // 0x09C
    volatile uint32_t GCR;             // 0x0A0
    volatile uint32_t RESERVED6;       // 0x0A4
    volatile uint32_t SRDAMR;          // 0x0A8
    volatile uint32_t RESERVED7;       // 0x0AC
    
    volatile uint32_t CKGAENR;         // 0x0B0
    volatile uint32_t RESERVED8[7];    // 0x0B4–0x0CF
    volatile uint32_t RSR;             // 0x0D0
    volatile uint32_t AHB3ENR;         // 0x0D4
    volatile uint32_t AHB1ENR;         // 0x0D8
    volatile uint32_t AHB2ENR;         // 0x0DC
    volatile uint32_t AHB4ENR;         // 0x0E0
    volatile uint32_t APB3ENR;         // 0x0E4
    volatile uint32_t APB1LENR;        // 0x0E8
    volatile uint32_t APB1HENR;        // 0x0EC
    volatile uint32_t APB2ENR;         // 0x0F0

    volatile uint32_t APB4ENR;         // 0x0F4
    volatile uint32_t RESERVED9;       // 0x0F8
    volatile uint32_t AHB3LPENR;       // 0x0FC
    volatile uint32_t AHB1LPENR;       // 0x100
    volatile uint32_t AHB2LPENR;       // 0x104
    volatile uint32_t AHB4LPENR;       // 0x108
    volatile uint32_t APB3LPENR;       // 0x10C
    volatile uint32_t APB1LLPENR;      // 0x110
    volatile uint32_t APB1HLPENR;      // 0x114
    volatile uint32_t APB2LPENR;       // 0x118
    volatile uint32_t APB4LPENR;       // 0x11C
    volatile uint32_t RESERVED10[4]; // 0x120–0x12F
} RCC_RegDef_t;

_Static_assert(offsetof(RCC_RegDef_t, PLLCKSELR) == 0x28U,
               "PLLCKSELR offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, CDCCIPR) == 0x4CU,
               "CDCCIPR offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, CDCCIP1R) == 0x50U,
               "CDCCIP1R offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, AHB4ENR) == 0xE0U,
               "AHB4ENR offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, APB2ENR) == 0xF0U,
               "APB2ENR offset incorrect");

// #endif

/* RCC Base Address */
// #define RCC_BASE 0x58024400UL

// typedef struct
// {
//     volatile uint32_t CR;                 // 0x0000
//     volatile uint32_t HSICFGR;            // 0x0004
//     volatile uint32_t CRRCR;              // 0x0008
//     volatile uint32_t CSICFGR;            // 0x000C
//     volatile uint32_t CFGR;               // 0x0010
//     volatile uint32_t CDCFGR1;            // 0x0014
//     volatile uint32_t CDCFGR2;            // 0x0018
//     volatile uint32_t SRDCFGR;            // 0x001C
//
//     volatile uint32_t PLLCKSELR;          // 0x0020
//     volatile uint32_t PLLCFGR;            // 0x0024
//     volatile uint32_t PLL1DIVR;           // 0x0028
//     volatile uint32_t PLL1FRACR;          // 0x002C
//
//     volatile uint32_t PLL2DIVR;           // 0x0030
//     volatile uint32_t PLL2FRACR;          // 0x0034
//
//     volatile uint32_t PLL3DIVR;           // 0x0038
//     volatile uint32_t PLL3FRACR;          // 0x003C
//
//     volatile uint32_t RESERVED0;          // 0x0040
//     volatile uint32_t RESERVED1;          // 0x0044
//
//     volatile uint32_t CDCCIP1R;           // 0x0048
//     volatile uint32_t CDCCIP2R;           // 0x004C
//     volatile uint32_t SRDCCIPR;           // 0x0050
//
//     volatile uint32_t RESERVED2;          // 0x0054
//
//     volatile uint32_t CIER;               // 0x0058
//     volatile uint32_t CIFR;               // 0x005C
//     volatile uint32_t CICR;               // 0x0060
//
//     volatile uint32_t RESERVED3;          // 0x0064
//     volatile uint32_t BDCR;               // 0x0068
//     volatile uint32_t CSR;                // 0x0070
//
//     volatile uint32_t RESERVED4;          // 0x0070
//     volatile uint32_t RESERVED5;          // 0x0074

//     volatile uint32_t AHB3RSTR;           // 0x0078
//     volatile uint32_t AHB1RSTR;           // 0x007C
//     volatile uint32_t AHB2RSTR;           // 0x0080
//     volatile uint32_t AHB4RSTR;           // 0x0084

//     volatile uint32_t APB3RSTR;           // 0x0088
//     volatile uint32_t APB1LRSTR;          // 0x008C
//     volatile uint32_t APB1HRSTR;          // 0x0090
//     volatile uint32_t APB2RSTR;           // 0x0094
//     volatile uint32_t APB4RSTR;           // 0x0098

//     volatile uint32_t GCR;                // 0x009C

//     volatile uint32_t RESERVED6;          // 0x00A0
//     volatile uint32_t RESERVED7;          // 0x00A4
//     volatile uint32_t RESERVED8;          // 0x00A8
//     volatile uint32_t RESERVED9;          // 0x00AC

//     volatile uint32_t D3AMR;              // 0x00B0

//     volatile uint32_t RESERVED10[7];      // 0x00B4 - 0x00CC

//     volatile uint32_t RSR;                // 0x00D0

//     volatile uint32_t AHB3ENR;            // 0x00D4
//     volatile uint32_t AHB1ENR;            // 0x00D8
//     volatile uint32_t AHB2ENR;            // 0x00DC
//     volatile uint32_t AHB4ENR;            // 0x00E0

//     volatile uint32_t APB3ENR;            // 0x00E4
//     volatile uint32_t APB1LENR;           // 0x00E8
//     volatile uint32_t APB1HENR;           // 0x00EC
//     volatile uint32_t APB2ENR;            // 0x00F0
//     volatile uint32_t APB4ENR;            // 0x00F4

//     volatile uint32_t RESERVED11;         // 0x00F8

//     volatile uint32_t AHB3LPENR;          // 0x00FC
//     volatile uint32_t AHB1LPENR;          // 0x0100
//     volatile uint32_t AHB2LPENR;          // 0x0104
//     volatile uint32_t AHB4LPENR;          // 0x0108

//     volatile uint32_t APB3LPENR;          // 0x010C
//     volatile uint32_t APB1LLPENR;         // 0x0110
//     volatile uint32_t APB1HLPENR;         // 0x0114
//     volatile uint32_t APB2LPENR;          // 0x0118
//     volatile uint32_t APB4LPENR;          // 0x011C

//     volatile uint32_t RESERVED12[4];      // 0x0120 - 0x012C

// } RCC_RegDef_t;

 #define RCC ((RCC_RegDef_t *)RCC_BASE_ADDRESS)


#define GPIOA_PCLK_EN()      (RCC->AHB4ENR |= (1<<0))
#define GPIOB_PCLK_EN()      (RCC->AHB4ENR |= (1<<1))
#define GPIOC_PCLK_EN()      (RCC->AHB4ENR |= (1<<2))
#define GPIOD_PCLK_EN()      (RCC->AHB4ENR |= (1<<3))
#define GPIOE_PCLK_EN()      (RCC->AHB4ENR |= (1<<4))
#define GPIOF_PCLK_EN()      (RCC->AHB4ENR |= (1<<5))
#define GPIOG_PCLK_EN()      (RCC->AHB4ENR |= (1<<6))
#define GPIOH_PCLK_EN()      (RCC->AHB4ENR |= (1<<7))
#define GPIOI_PCLK_EN()      (RCC->AHB4ENR |= (1<<8))
#define GPIOJ_PCLK_EN()      (RCC->AHB4ENR |= (1<<9))
#define GPIOK_PCLK_EN()      (RCC->AHB4ENR |= (1<<10))

#define GPIOA_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<0))
#define GPIOB_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<1))
#define GPIOC_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<2))
#define GPIOD_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<3))
#define GPIOE_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<4))
#define GPIOF_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<5))
#define GPIOG_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<6))
#define GPIOH_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<7))
#define GPIOI_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<8))
#define GPIOJ_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<9))
#define GPIOK_PCLK_DI()      (RCC->AHB4ENR &= ~(1<<10))

#define GPIOA_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<0); RCC->AHB4RSTR &= ~(1U<<0);}while(0)
#define GPIOB_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<1); RCC->AHB4RSTR &= ~(1U<<1);}while(0)
#define GPIOC_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<2); RCC->AHB4RSTR &= ~(1U<<2);}while(0)
#define GPIOD_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<3); RCC->AHB4RSTR &= ~(1U<<3);}while(0)
#define GPIOE_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<4); RCC->AHB4RSTR &= ~(1U<<4);}while(0)
#define GPIOF_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<5); RCC->AHB4RSTR &= ~(1U<<5);}while(0)
#define GPIOG_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<6); RCC->AHB4RSTR &= ~(1U<<6);}while(0)
#define GPIOH_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<7); RCC->AHB4RSTR &= ~(1U<<7);}while(0)
#define GPIOI_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<8); RCC->AHB4RSTR &= ~(1U<<8);}while(0)
#define GPIOJ_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<9); RCC->AHB4RSTR &= ~(1U<<9);}while(0)
#define GPIOK_REG_RESET()  do{ RCC->AHB4RSTR |= (1U<<10); RCC->AHB4RSTR &= ~(1U<<10);}while(0)


#define SYSCFG_PCLK_EN()    (RCC->APB4ENR |= (1U << 1))
#define SYSCFG_PCLK_DI()    (RCC->APB4ENR &= ~(1U << 1))
#define SYSCFG_PCLK_RESET() do { RCC->APB4RSTR |= (1U << 0); RCC->APB4RSTR &= ~(1U << 0); } while(0)


/******************************************************************************
 *                         USART Peripheral Clock Control
 ******************************************************************************/

/* USART Peripheral Clock Enable */

#define USART1_PCLK_EN()      (RCC->APB2ENR   |= (1U << 4))
#define USART2_PCLK_EN()      (RCC->APB1LENR |= (1U << 17))
#define USART3_PCLK_EN()      (RCC->APB1LENR |= (1U << 18))
#define UART4_PCLK_EN()       (RCC->APB1LENR |= (1U << 19))
#define UART5_PCLK_EN()       (RCC->APB1LENR |= (1U << 20))
#define USART6_PCLK_EN()      (RCC->APB2ENR   |= (1U << 5))
#define UART7_PCLK_EN()       (RCC->APB1LENR |= (1U << 30))
#define UART8_PCLK_EN()       (RCC->APB1LENR |= (1U << 31))

/* USART Peripheral Clock Disable */

#define USART1_PCLK_DI()      (RCC->APB2ENR   &= ~(1U << 4))
#define USART2_PCLK_DI()      (RCC->APB1LENR &= ~(1U << 17))
#define USART3_PCLK_DI()      (RCC->APB1LENR &= ~(1U << 18))
#define UART4_PCLK_DI()       (RCC->APB1LENR &= ~(1U << 19))
#define UART5_PCLK_DI()       (RCC->APB1LENR &= ~(1U << 20))
#define USART6_PCLK_DI()      (RCC->APB2ENR   &= ~(1U << 5))
#define UART7_PCLK_DI()       (RCC->APB1LENR &= ~(1U << 30))
#define UART8_PCLK_DI()       (RCC->APB1LENR &= ~(1U << 31))

/* SPI Peripheral Clock Enable */

#define SPI1_PCLK_EN()      (RCC->APB2ENR   |= (1U << 12))
#define SPI2_PCLK_EN()      (RCC->APB1LENR |= (1U << 14))
#define SPI3_PCLK_EN()      (RCC->APB1LENR |= (1U << 15))
#define SPI4_PCLK_EN()      (RCC->APB2ENR |= (1U << 13))
#define SPI5_PCLK_EN()      (RCC->APB2ENR |= (1U << 20))
#define SPI6_PCLK_EN()      (RCC->APB4ENR   |= (1U << 5))

/* SPI Peripheral Clock Disable */

#define SPI1_PCLK_DI()      (RCC->APB2ENR   &= ~(1U << 12))
#define SPI2_PCLK_DI()      (RCC->APB1LENR &= ~(1U << 14))
#define SPI3_PCLK_DI()      (RCC->APB1LENR &= ~(1U << 15))
#define SPI4_PCLK_DI()      (RCC->APB2ENR &= ~(1U << 13))
#define SPI5_PCLK_DI()      (RCC->APB2ENR &= ~(1U << 20))
#define SPI6_PCLK_DI()      (RCC->APB4ENR   &= ~(1U << 5))

#endif /* RCC_DRIVER_H */
#endif /* STM32H7XX_RCC_H_ */
