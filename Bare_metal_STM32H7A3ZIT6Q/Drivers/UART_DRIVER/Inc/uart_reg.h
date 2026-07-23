/******************************************************************************
 * @file    usart_reg.h
 * @brief   STM32H7 USART Register Definitions
 * @author  Manoj Kumar
 ******************************************************************************/

#ifndef USART_REG_H_
#define USART_REG_H_


/******************************************************************************
 *                              Header Files
 *****************************************************************************/

#include <stdint.h>

/******************************************************************************
 *                              USART Register Structure
 *****************************************************************************/

typedef struct
{
    volatile uint32_t CR1;        /* Offset: 0x00 */
    volatile uint32_t CR2;        /* Offset: 0x04 */
    volatile uint32_t CR3;        /* Offset: 0x08 */
    volatile uint32_t BRR;        /* Offset: 0x0C */
    volatile uint32_t GTPR;       /* Offset: 0x10 */
    volatile uint32_t RTOR;       /* Offset: 0x14 */
    volatile uint32_t RQR;        /* Offset: 0x18 */
    volatile uint32_t ISR;        /* Offset: 0x1C */
    volatile uint32_t ICR;        /* Offset: 0x20 */
    volatile uint32_t RDR;        /* Offset: 0x24 */
    volatile uint32_t TDR;        /* Offset: 0x28 */
    volatile uint32_t PRESC;      /* Offset: 0x2C */

} USART_RegDef_t;

/******************************************************************************
 *                              USART Base Addresses
 *****************************************************************************/

#define USART1_BASE_ADDRESS      (0x40011000UL)
#define USART2_BASE_ADDRESS      (0x40004400UL)
#define USART3_BASE_ADDRESS      (0x40004800UL)

#define UART4_BASE_ADDRESS       (0x40004C00UL)
#define UART5_BASE_ADDRESS       (0x40005000UL)

#define USART6_BASE_ADDRESS      (0x40011400UL)

#define UART7_BASE_ADDRESS       (0x40007800UL)
#define UART8_BASE_ADDRESS       (0x40007C00UL)

/******************************************************************************
 *                              USART Peripheral Definitions
 *****************************************************************************/

#define USART1    ((USART_RegDef_t *)USART1_BASE_ADDRESS)
#define USART2    ((USART_RegDef_t *)USART2_BASE_ADDRESS)
#define USART3    ((USART_RegDef_t *)USART3_BASE_ADDRESS)

#define UART4     ((USART_RegDef_t *)UART4_BASE_ADDRESS)
#define UART5     ((USART_RegDef_t *)UART5_BASE_ADDRESS)

#define USART6    ((USART_RegDef_t *)USART6_BASE_ADDRESS)

#define UART7     ((USART_RegDef_t *)UART7_BASE_ADDRESS)
#define UART8     ((USART_RegDef_t *)UART8_BASE_ADDRESS)

/******************************************************************************
 *                              Register Offsets
 *****************************************************************************/

#define USART_CR1_OFFSET         (0x00UL)
#define USART_CR2_OFFSET         (0x04UL)
#define USART_CR3_OFFSET         (0x08UL)
#define USART_BRR_OFFSET         (0x0CUL)
#define USART_GTPR_OFFSET        (0x10UL)
#define USART_RTOR_OFFSET        (0x14UL)
#define USART_RQR_OFFSET         (0x18UL)
#define USART_ISR_OFFSET         (0x1CUL)
#define USART_ICR_OFFSET         (0x20UL)
#define USART_RDR_OFFSET         (0x24UL)
#define USART_TDR_OFFSET         (0x28UL)
#define USART_PRESC_OFFSET       (0x2CUL)

#ifndef USART_ISR_PE
#define USART_ISR_PE           (1UL << 0U)
#endif
#ifndef USART_ISR_FE
#define USART_ISR_FE           (1UL << 1U)
#endif
#ifndef USART_ISR_NE
#define USART_ISR_NE           (1UL << 2U)
#endif
#ifndef USART_ISR_ORE
#define USART_ISR_ORE          (1UL << 3U)
#endif
#ifndef USART_ISR_IDLE
#define USART_ISR_IDLE         (1UL << 4U)
#endif
#ifndef USART_ISR_RXNE_RXFNE
#define USART_ISR_RXNE_RXFNE   (1UL << 5U)
#endif
#ifndef USART_ISR_TC
#define USART_ISR_TC           (1UL << 6U)
#endif
#ifndef USART_ISR_TXE_TXFNF
#define USART_ISR_TXE_TXFNF    (1UL << 7U)
#endif

#ifndef USART_CR1_UE
#define USART_CR1_UE            (1UL << 0U)   /* UART Enable */
#endif
#ifndef USART_CR1_RE
#define USART_CR1_RE            (1UL << 2U)   /* Receiver Enable */
#endif
#ifndef USART_CR1_TE
#define USART_CR1_TE            (1UL << 3U)   /* Transmitter Enable */
#endif
#ifndef USART_CR1_RXNEIE
#define USART_CR1_RXNEIE        (1UL << 5U)   /* RXNE Interrupt Enable */
#endif
#ifndef USART_CR1_TCIE
#define USART_CR1_TCIE          (1UL << 6U)   /* Transmission Complete Interrupt Enable */
#endif
#ifndef USART_CR1_TXEIE
#define USART_CR1_TXEIE         (1UL << 7U)   /* TXE Interrupt Enable */
#endif
#ifndef USART_CR1_PEIE
#define USART_CR1_PEIE          (1UL << 8U)   /* Parity Error Interrupt Enable */
#endif

#ifndef USART_CR3_OVRDIS
#define USART_CR3_OVRDIS        (1UL << 12U)  /* Overrun Disable */
#endif
#ifndef USART_CR3_DMAR
#define USART_CR3_DMAR          (1UL << 6U)   /* DMA Enable Receiver */
#endif
#ifndef USART_CR3_DMAT
#define USART_CR3_DMAT          (1UL << 7U)   /* DMA Enable Transmitter */
#endif

#ifndef USART_ISR_BUSY
#define USART_ISR_BUSY          (1UL << 16U)  /* Busy Flag */
#endif

#endif /* USART_REG_H_ */
