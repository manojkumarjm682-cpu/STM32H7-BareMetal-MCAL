
#ifndef STM32H7XX_H
#define STM32H7XX_H

#include <stdint.h>

#define IRQ_NO_EXTI15_10 40

#define SYSCFG_BASEADDR 0x58000400U

#define SYSCFG ((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

typedef struct
{
	volatile uint32_t RESERVED;
    volatile uint32_t PMCR;        /* 0x00 */
    volatile uint32_t EXTICR[4];   /* 0x04 - 0x10 */
    uint32_t RESERVED1[2];         /* 0x14 - 0x18 */
    volatile uint32_t CCCSR;       /* 0x1C */
    volatile uint32_t CCVR;        /* 0x20 */
    volatile uint32_t CCCR;        /* 0x24 */
    volatile uint32_t PWRCR;       /* 0x28 */

}SYSCFG_RegDef_t;

#define EXTI_BASEADDR      0x58000000UL

#define EXTI ((EXTI_RegDef_t*)EXTI_BASEADDR)

typedef struct
{
    volatile uint32_t RTSR1;      /* 0x00 */
    volatile uint32_t FTSR1;      /* 0x04 */
    volatile uint32_t SWIER1;     /* 0x08 */
    volatile uint32_t D3PMR1;     /* 0x0C */
    volatile uint32_t D3PCR1L;    /* 0x10 */
    volatile uint32_t D3PCR1H;    /* 0x14 */
    uint32_t RESERVED1[2];        /* 0x18 - 0x1C */

    volatile uint32_t IMR1;       /* 0x20 (IMPORTANT - some H7 variants still use this alias) */
    volatile uint32_t EMR1;       /* 0x24 */
    volatile uint32_t PR1;        /* 0x28 */

    uint32_t RESERVED2;           /* 0x2C */

    volatile uint32_t RTSR2;      /* 0x30 */
    volatile uint32_t FTSR2;      /* 0x34 */
    volatile uint32_t SWIER2;     /* 0x38 */
    volatile uint32_t D3PMR2;     /* 0x3C */
    volatile uint32_t D3PCR2L;    /* 0x40 */
    volatile uint32_t D3PCR2H;    /* 0x44 */
    uint32_t RESERVED3[2];        /* 0x48 - 0x4C */

    volatile uint32_t IMR2;       /* 0x50 */
    volatile uint32_t EMR2;       /* 0x54 */
    volatile uint32_t PR2;        /* 0x58 */

    uint32_t RESERVED4[9];        /* fill gap */

    volatile uint32_t CPUIMR1;    /* 0x80  ✔ THIS MUST MATCH DOC */
    volatile uint32_t CPUEMR1;    /* 0x84 */
    volatile uint32_t CPUPR1;     /* 0x88 */

} EXTI_RegDef_t;

#define IRQ_NO_EXTI15_10          40
#define NO_PR_BITS_IMPLEMENTED    4U

/****************************************************
 * NVIC Priority Registers Base Address
 ****************************************************/

#define NVIC_PR_BASE_ADDR ((volatile uint32_t*)0xE000E400)
/****************************************************
 * NVIC ISER Registers
 ****************************************************/

#define NVIC_ISER0   ((volatile uint32_t*)0xE000E100)
#define NVIC_ISER1   ((volatile uint32_t*)0xE000E104)
#define NVIC_ISER2   ((volatile uint32_t*)0xE000E108)
#define NVIC_ISER3   ((volatile uint32_t*)0xE000E10C)

/****************************************************
 * NVIC ICER Registers
 ****************************************************/

#define NVIC_ICER0   ((volatile uint32_t*)0xE000E180)
#define NVIC_ICER1   ((volatile uint32_t*)0xE000E184)
#define NVIC_ICER2   ((volatile uint32_t*)0xE000E188)
#define NVIC_ICER3   ((volatile uint32_t*)0xE000E18C)

#endif
