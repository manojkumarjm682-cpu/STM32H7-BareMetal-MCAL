#include "stm32h7xx_rcc.h"
#include "stm32h7xx_gpio.h"

#include "spi_types.h"
#include "spi_reg.h"
#include "spi_cfg.h"
#include "spi.h"

#include "stdint.h"
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>


void SPI_init(void);
void SPI_dinit(void);

static void SPI_EnableClock(SPI_ChannelType Channel);
static void SPI_DisableClock(SPI_ChannelType Channel);

static SPI_Reg_Def_t *SPI_GetPeripheral(SPI_ChannelType Channel);
static void SPI_GPIO_Init(SPI_ChannelType Channel);   // <-- add this

SPI_StatusType SPI_Transmit(uint32_t Channel, uint8_t Data);
SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data);

SPI_ReturnType SPI_TransmitReceive(uint32_t Channel,
                                   uint8_t TxData,
                                   uint8_t *RxData);
volatile uint32_t PA5_Status;


void SPI_CS_High(void);
void SPI_CS_Low(void);

static void SPI1_Clock_Init(void)
{

    /* Step 1: Enable HSI */
    RCC->CR |= (1UL << 0U);

    /* Step 2: Wait until HSI is ready */
    while ((RCC->CR & (1UL << 2U)) == 0U)
    {
        /* Wait */
    }

    /* Step 3: Select HSI as peripheral clock (CLKP)
     * CKPERSEL[29:28] = 00
     */
    RCC->CDCCIPR &= ~(3UL << 28U);

    /* Step 4: Select CLKP as SPI1/2/3 kernel clock
     * SPI123SEL[14:12] = 100
     */
    RCC->CDCCIP1R &= ~(7UL << 12U);
    RCC->CDCCIP1R |=  (4UL << 12U);

}

void SPI_init(void)
{
    uint32_t Index_u32;
    SPI_Reg_Def_t *SPITx = NULL;

    for (Index_u32 = 0U; Index_u32 < SPI_NumberOfChannels; Index_u32++)
    {
        SPI_EnableClock(SPI_Config[Index_u32].Channel);
        SPITx = SPI_GetPeripheral(SPI_Config[Index_u32].Channel);

        if (SPITx == NULL)
        {
            continue;
        }

        if (SPI_Config[Index_u32].Channel == SPI_CHANNEL_1)
        {
            SPI1_Clock_Init();
        }

        SPI_EnableClock(SPI_Config[Index_u32].Channel);
        /*--------------------------------------------------
         * Step 3. Keep SPI disabled during configuration
         *--------------------------------------------------*/
        SPITx->SPI_CR1 = 0U;


        /*--------------------------------------------------
         * Step 4. Configure SPI_CFG1
         *
         * DSIZE   = 8-bit data
         * FTHLV   = 1 data frame
         * TXDMAEN = 0
         * RXDMAEN = 0
         * MBR     = configured baud-rate prescaler
         * CRC     = disabled
         *--------------------------------------------------*/
        SPITx->SPI_CFG1 = 0U;

        /* Data size */
        /* Bits 4:0 DSIZE[4:0]: number of bits in at single SPI data frame */
        /* The most significant bit at DSIZE bit field is reserved at the peripheral instances where
           data size is limited to 16-bit. */
        SPITx->SPI_CFG1 |=
            ((SPI_Config[Index_u32].DataSize & 0x1FU) << 0);  
    

        /* FIFO threshold = 1 data frame  Bits 8:5 FTHLV[3:0]: FIFO threshold level */
        SPITx->SPI_CFG1 |=
            (((uint32_t)SPI_Config[Index_u32].FifoThreshold & 0x0FU) << 5);

        /* DMA disabled */
        SPITx->SPI_CFG1 &= ~(1U << 14);   /* RXDMAEN */
        SPITx->SPI_CFG1 &= ~(1U << 15);   /* TXDMAEN */

        /* Baud-rate prescaler */
        SPITx->SPI_CFG1 |=
            ((SPI_Config[Index_u32].BaudRate & 0x07U) << 28);


        /*--------------------------------------------------
         * Step 5. Configure SPI_CFG2
         *
         * R1       0x00001000  SSI = 1, SPE = 0
         * CFG2     0x04400000  MASTER = 1, SSM = 1
         *
         * Target: CFG2 = 0x04400000
         *
         * For the current configuration:
         * - MASTER = 1: required.
         * - SSM = 1: software slave management.
         * - SSI = 1: internal SS high.
         * - COMM = 00: full duplex.
         * - CPOL = 0 and CPHA = 0: Mode 0.
         * - LSBFRST = 0: MSB first.
         * - SSOE = 0: hardware SS output disabled.
         *
         * No additional CFG2 bits are needed to select this mode.
         * Keep SPE = 0 during configuration. Enable SPI using
         * CR1.SPE = 1 after CFG1, CFG2, GPIO, and other settings
         * are configured.
         *--------------------------------------------------*/
        /* Disable SPI before configuration */
        SPITx->SPI_CR1 = 0U;

        /* Configure software slave management */
        SPITx->SPI_CFG2 |= (1U << 26);

        /* Set internal SS signal high */
        SPITx->SPI_CR1 |= (1U << 12);

        /* Select master mode */
        SPITx->SPI_CFG2 |= (1U << 22);

        /* Full duplex: COMM[1:0] = 00 */
        SPITx->SPI_CFG2 &= ~(0x03U << 17);

        /* MSB first: LSBFRST = 0 */
        SPITx->SPI_CFG2 &= ~(1U << 23);

        /* SPI Mode 0: CPOL = 0, CPHA = 0 */
        SPITx->SPI_CFG2 &= ~((1U << 25) | (1U << 24));

        /* Disable hardware SS output */
        SPITx->SPI_CFG2 &= ~(1U << 29);

        /* Check register again */
        /*--------------------------------------------------
         * Step 6. Configure SPI_CR2
         *
         * TSIZE = 0
         *
         * Transfer size will be configured during
         * transmission.
         *--------------------------------------------------*/
        SPITx->SPI_CR2 = 0U;


        /*--------------------------------------------------
         * Step 7. Disable SPI interrupts
         *--------------------------------------------------*/
        SPITx->SPI_IER = 0U;


        /*--------------------------------------------------
         * Step 8. Clear pending SPI status flags
         *--------------------------------------------------*/
        SPITx->SPI_IFCR = 0xFFFFFFFFU;


        /*--------------------------------------------------
         * Step 9. Configure GPIO / Alternate Function
         *--------------------------------------------------*/
        SPI_GPIO_Init(SPI_Config[Index_u32].Channel);


        /*--------------------------------------------------
         * Step 10. Enable SPI
         *--------------------------------------------------*/
        SPITx->SPI_CR1 |= (1U << 0);

    }

}

void SPI_dinit(void)
{
    uint32_t Index_u32;

    for (Index_u32 = 0; Index_u32 < SPI_NumberOfChannels; Index_u32++)
    {
        SPI_DisableClock(SPI_Config[Index_u32].Channel);
    }
}

static void SPI_EnableClock(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            SPI1_PCLK_EN();
            break;

        case SPI_CHANNEL_2:
            SPI2_PCLK_EN();
            break;

        case SPI_CHANNEL_3:
            SPI3_PCLK_EN();
            break;

        case SPI_CHANNEL_4:
            SPI4_PCLK_EN();
            break;

        case SPI_CHANNEL_5:
            SPI5_PCLK_EN();
            break;

        case SPI_CHANNEL_6:
            SPI6_PCLK_EN();
            break;

        default:
            break;
    }
}

static void SPI_DisableClock(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            SPI1_PCLK_DI();
            break;

        case SPI_CHANNEL_2:
            SPI2_PCLK_DI();
            break;

        case SPI_CHANNEL_3:
            SPI3_PCLK_DI();
            break;

        case SPI_CHANNEL_4:
            SPI4_PCLK_DI();
            break;

        case SPI_CHANNEL_5:
            SPI5_PCLK_DI();
            break;

        case SPI_CHANNEL_6:
            SPI6_PCLK_DI();
            break;

        default:
            break;
    }
}

static SPI_Reg_Def_t *SPI_GetPeripheral(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            return SPI1;

        case SPI_CHANNEL_2:
            return SPI2;

        case SPI_CHANNEL_3:
            return SPI3;

        case SPI_CHANNEL_4:
            return SPI4;

        case SPI_CHANNEL_5:
            return SPI5;

        case SPI_CHANNEL_6:
            return SPI6;

        default:
            return NULL;
    }
}


static void SPI_GPIO_Init(SPI_ChannelType Channel)
{
    GPIO_Handle_t GPIOHandle;
    
    switch (Channel)
    {
    case SPI_CHANNEL_1:
        GPIOHandle.pGPIOx = GPIOA;
        GPIOHandle.GPIO_PinConfig.GPIO_PinMode       = GPIO_MODE_ALTFN;
        GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode = GPIO_AF5;
        GPIOHandle.GPIO_PinConfig.GPIO_PinOPType     = GPIO_OP_TYPE_PP;
        GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_NO_PUPD;
        GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed      = GPIO_SPEED_VERYHIGH;

        GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_5;
        GPIO_Init(&GPIOHandle);

        GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_6;
        GPIO_Init(&GPIOHandle);

        GPIOHandle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_7;
        GPIO_Init(&GPIOHandle);
        break;
    
    default:
        break;
    }

}



SPI_StatusType SPI_Transmit(uint32_t Channel, uint8_t Data)
{
    SPI_Reg_Def_t *SPITx = SPI_GetPeripheral((SPI_ChannelType)Channel);
    uint32_t Timeout_u32 = 0U;
    uint8_t DummyRx_u8;

    /* STEP 1: Validate the SPI channel. */
    if (SPITx == NULL)
    {
        return SPI_RESULT_ERROR;
    }

    /* STEP 2: Disable SPI before configuring the transfer size. */
    SPITx->SPI_CR1 &= ~SPI_CR1_SPE;

    /* STEP 3: Clear the previous end-of-transfer flag. */
    SPITx->SPI_IFCR = SPI_IFCR_EOTC;

    /* STEP 4: Configure TSIZE for one frame. */
    SPITx->SPI_CR2 &= ~SPI_CR2_TSIZE_MASK;
    SPITx->SPI_CR2 |= 1U;

    /* STEP 5: Select the external slave. */
    SPI_CS_Low();

    /* STEP 6: Enable SPI and start the master transfer. */
    SPITx->SPI_CR1 |= SPI_CR1_SPE;
    SPITx->SPI_CR1 |= SPI_CR1_CSTART;

    /* STEP 7: Wait until the transmit FIFO can accept data. */
    Timeout_u32 = 0U;
    while ((SPITx->SPI_SR & SPI_SR_TXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transmit_Timeout;
        }
    }

    /* STEP 8: Write the byte; this generates the SPI clocks. */
    *((volatile uint8_t *)&SPITx->SPI_TXDR) = Data;

    /* STEP 9: Wait for the simultaneously received frame. */
    Timeout_u32 = 0U;
    while ((SPITx->SPI_SR & SPI_SR_RXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transmit_Timeout;
        }
    }

    /* STEP 10: Read and discard the received frame. */
    DummyRx_u8 = *((volatile uint8_t *)&SPITx->SPI_RXDR);
    (void)DummyRx_u8;

    /* STEP 11: Wait for the transfer to finish. */
    Timeout_u32 = 0U;
    while ((SPITx->SPI_SR & SPI_SR_EOT) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transmit_Timeout;
        }
    }

    /* STEP 12: Clear EOT and disable SPI. */
    SPITx->SPI_IFCR = SPI_IFCR_EOTC;
    SPITx->SPI_CR1 &= ~SPI_CR1_SPE;

    /* STEP 13: Deselect the external slave. */
    SPI_CS_High();

    return SPI_RESULT_OK;

SPI_Transmit_Timeout:
    /* STEP 14: Stop the transfer and clean up after a timeout. */
    SPITx->SPI_CR1 &= ~SPI_CR1_CSTART;
    SPITx->SPI_CR1 &= ~SPI_CR1_SPE;
    SPITx->SPI_IFCR = SPI_IFCR_EOTC;
    SPI_CS_High();

    return SPI_RESULT_TIMEOUT;
}

SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data)
{

    SPI_Reg_Def_t *SPIRx = NULL;
    uint32_t Timeout_u32 = 0U;

    /*--------------------------------------------------
     * STEP 1: Get SPI peripheral
     *--------------------------------------------------*/
    SPIRx = SPI_GetPeripheral(Channel);

    if ((SPIRx == NULL) || (Data == NULL))
    {
        return E_NOT_OK;
    }

    /*--------------------------------------------------
     * STEP 2: Wait until RX data is available
     *
     * RXP = 1 -> Receive FIFO contains data
     *--------------------------------------------------*/
    while ((SPIRx->SPI_SR & (1UL << 0U)) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            return SPI_STATUS_TIMEOUT;
        }
    }

    *Data = SPIRx->SPI_RXDR;
    return E_OK;
}




SPI_ReturnType SPI_TransmitReceive(uint32_t Channel,
                                   uint8_t TxData,
                                   uint8_t *RxData)
{
    SPI_Reg_Def_t *SPIx = NULL;
    uint32_t Timeout_u32 = 0U;

    /* Validate receive pointer */
    if (RxData == NULL)
    {
        return SPI_RESULT_ERROR;
    }

    *RxData = 0U;

    /* Get SPI peripheral */
    SPIx = SPI_GetPeripheral(Channel);

    if (SPIx == NULL)
    {
        return SPI_RESULT_ERROR;
    }

    /* STEP 1: Disable SPI */
    SPIx->SPI_CR1 &= ~SPI_CR1_SPE;

    /* STEP 2: Clear pending SPI status flags */
    SPIx->SPI_IFCR = 0xFFFFFFFFU;                   /* MANOJ*/

    /* STEP 3: Configure transfer size = 1 frame */
    SPIx->SPI_CR2 &= ~SPI_CR2_TSIZE_MASK;
    SPIx->SPI_CR2 |= 1U;

    /* STEP 4: Enable SPI */
    SPIx->SPI_CR1 |= SPI_CR1_SPE;

    /* STEP 5: Start transfer */
    SPIx->SPI_CR1 |= SPI_CR1_CSTART;

    /* STEP 6: Wait until TX buffer is ready */
    Timeout_u32 = 0U;

    while ((SPIx->SPI_SR & SPI_SR_TXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transfer_Timeout;
        }
    }

    /* STEP 7: Write transmit data */
    *((volatile uint8_t *)&SPIx->SPI_TXDR) = TxData;

    /* STEP 8: Wait until receive data is available */
    Timeout_u32 = 0U;

    while ((SPIx->SPI_SR & SPI_SR_RXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transfer_Timeout;
        }
    }

    /* STEP 9: Read received data */
    *RxData = *((volatile uint8_t *)&SPIx->SPI_RXDR);

    /* STEP 10: Wait until transfer is complete */
    Timeout_u32 = 0U;

    while ((SPIx->SPI_SR & SPI_SR_EOT) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            goto SPI_Transfer_Timeout;
        }
    }

    /* STEP 11: Disable SPI */
    SPIx->SPI_CR1 &= ~SPI_CR1_SPE;

    /* STEP 12: Clear End Of Transfer flag */
    SPIx->SPI_IFCR = SPI_IFCR_EOTC;

    return SPI_RESULT_OK;

SPI_Transfer_Timeout:

    /* Disable SPI after timeout */
    SPIx->SPI_CR1 &= ~SPI_CR1_SPE;

    /* Clear End Of Transfer flag */
    SPIx->SPI_IFCR = SPI_IFCR_EOTC;

    return SPI_RESULT_TIMEOUT;
}


void SPI_CS_High(void)
{
    GPIO_Handle_t GPIOHandle;

    GPIOHandle.pGPIOx = GPIOB;

    GPIOHandle.pGPIOx->BSRR = (1UL << SPI_CS_PIN);
}

void SPI_CS_Low(void)
{
    GPIO_Handle_t GPIOHandle;

    GPIOHandle.pGPIOx = GPIOB;

    GPIOHandle.pGPIOx->BSRR = (1UL << (SPI_CS_PIN + 16U));
}

SPI_StatusType SPI_GetRegisterSnapshot(
    uint32_t Channel,
    SPI_RegisterSnapshotType *Snapshot)
{
    SPI_Reg_Def_t *SPIx =
        SPI_GetPeripheral((SPI_ChannelType)Channel);

    if ((SPIx == NULL) || (Snapshot == NULL))
    {
        return E_NOT_OK;
    }

    Snapshot->CR1  = SPIx->SPI_CR1;
    Snapshot->CR2  = SPIx->SPI_CR2;
    Snapshot->CFG1 = SPIx->SPI_CFG1;
    Snapshot->CFG2 = SPIx->SPI_CFG2;
    Snapshot->SR   = SPIx->SPI_SR;

    return E_OK;
}