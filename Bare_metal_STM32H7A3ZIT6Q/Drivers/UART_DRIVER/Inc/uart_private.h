#ifndef USART_PRIVATE_H_
#define USART_PRIVATE_H_

/******************************************************************************
 * @file    usart_private.h
 * @brief   USART Private Macros and Bit Definitions
 * @author  Manoj Kumar
 ******************************************************************************/

/******************************************************************************
 *                              CR1 Register
 *****************************************************************************/

/* USART Enable */
#ifndef USART_CR1_UE_Pos
#define USART_CR1_UE_Pos             (0U)
#endif

/* USART Enable in Stop Mode */
#ifndef USART_CR1_UESM_Pos
#define USART_CR1_UESM_Pos           (1U)
#endif

/* Receiver Enable */
#ifndef USART_CR1_RE_Pos
#define USART_CR1_RE_Pos             (2U)
#endif

/* Transmitter Enable */
#ifndef USART_CR1_TE_Pos
#define USART_CR1_TE_Pos             (3U)
#endif

/* IDLE Interrupt Enable */
#ifndef USART_CR1_IDLEIE_Pos
#define USART_CR1_IDLEIE_Pos         (4U)
#endif

/* RX Not Empty Interrupt Enable */
#ifndef USART_CR1_RXNEIE_Pos
#define USART_CR1_RXNEIE_Pos         (5U)
#endif

/* Transmission Complete Interrupt Enable */
#ifndef USART_CR1_TCIE_Pos
#define USART_CR1_TCIE_Pos           (6U)
#endif

/* TX Empty Interrupt Enable */
#ifndef USART_CR1_TXEIE_Pos
#define USART_CR1_TXEIE_Pos          (7U)
#endif

/* Parity Error Interrupt Enable */
#ifndef USART_CR1_PEIE_Pos
#define USART_CR1_PEIE_Pos           (8U)
#endif

/* Parity Selection */
#ifndef USART_CR1_PS_Pos
#define USART_CR1_PS_Pos             (9U)
#endif

/* Parity Control Enable */
#ifndef USART_CR1_PCE_Pos
#define USART_CR1_PCE_Pos            (10U)
#endif

/* Wakeup Method */
#ifndef USART_CR1_WAKE_Pos
#define USART_CR1_WAKE_Pos           (11U)
#endif

/* Word Length Bit 0 */
#ifndef USART_CR1_M0_Pos
#define USART_CR1_M0_Pos             (12U)
#endif

/* Mute Mode Enable */
#ifndef USART_CR1_MME_Pos
#define USART_CR1_MME_Pos            (13U)
#endif

/* Character Match Interrupt Enable */
#ifndef USART_CR1_CMIE_Pos
#define USART_CR1_CMIE_Pos           (14U)
#endif

/* Oversampling Mode */
#ifndef USART_CR1_OVER8_Pos
#define USART_CR1_OVER8_Pos          (15U)
#endif

/* Driver Enable Mode */
#ifndef USART_CR1_DEDT_Pos
#define USART_CR1_DEDT_Pos           (16U)
#endif

/* Receiver Timeout Interrupt Enable */
#ifndef USART_CR1_RTOIE_Pos
#define USART_CR1_RTOIE_Pos          (26U)
#endif

/* End Of Block Interrupt Enable */
#ifndef USART_CR1_EOBIE_Pos
#define USART_CR1_EOBIE_Pos          (27U)
#endif

/* Word Length Bit 1 */
#ifndef USART_CR1_M1_Pos
#define USART_CR1_M1_Pos             (28U)
#endif

#ifndef USART_CR2_STOP_Pos
#define USART_CR2_STOP_Pos           12U
#endif

#endif /* USART_PRIVATE_H_ */
