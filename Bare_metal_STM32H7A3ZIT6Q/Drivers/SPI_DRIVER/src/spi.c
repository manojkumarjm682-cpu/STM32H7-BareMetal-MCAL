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

static void SPI_Log(const char *format, ...)
{
    char message[128];
    va_list args;

    va_start(args, format);
    (void)vsnprintf(message, sizeof(message), format, args);
    va_end(args);

    (void)printf("UART TASK 2 MANOJKUMAR J M\r\n");
    (void)printf("UART Task Running\r\n");
    (void)printf("%s\r\n", message);
    (void)fflush(stdout);
}

#define SPI_LOG(...) SPI_Log(__VA_ARGS__)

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
    SPI_LOG("SPI1 clock init: enabling HSI");

    /* Step 1: Enable HSI */
    RCC->CR |= (1UL << 0U);

    /* Step 2: Wait until HSI is ready */
    while ((RCC->CR & (1UL << 2U)) == 0U)
    {
        /* Wait */
    }

    SPI_LOG("HSI ready; selecting HSI as CLKP");

    /* Step 3: Select HSI as peripheral clock (CLKP)
     * CKPERSEL[29:28] = 00
     */
    RCC->CDCCIPR &= ~(3UL << 28U);

    /* Step 4: Select CLKP as SPI1/2/3 kernel clock
     * SPI123SEL[14:12] = 100
     */
    RCC->CDCCIP1R &= ~(7UL << 12U);
    RCC->CDCCIP1R |=  (4UL << 12U);

    SPI_LOG("SPI1 kernel clock source configured to CLKP (HSI)");
}

void SPI_init(void)
{
    uint32_t Index_u32;
    SPI_Reg_Def_t *SPITx = NULL;

    SPI_LOG("SPI init: %lu configured channel(s)",
            (unsigned long)SPI_NumberOfChannels);

    for (Index_u32 = 0U; Index_u32 < SPI_NumberOfChannels; Index_u32++)
    {
        SPI_LOG("Initializing channel %lu",
                (unsigned long)SPI_Config[Index_u32].Channel);

        SPI_EnableClock(SPI_Config[Index_u32].Channel);
        SPITx = SPI_GetPeripheral(SPI_Config[Index_u32].Channel);

        if (SPITx == NULL)
        {
            SPI_LOG("ERROR: invalid SPI channel");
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

        SPI_LOG("Channel %lu configured; enabling SPI",
                (unsigned long)SPI_Config[Index_u32].Channel);
    }

    SPI_LOG("SPI init complete");
}

void SPI_dinit(void)
{
    uint32_t Index_u32;

    SPI_LOG("SPI deinit");
    for (Index_u32 = 0; Index_u32 < SPI_NumberOfChannels; Index_u32++)
    {
        SPI_LOG("Disabling channel %lu",
                (unsigned long)SPI_Config[Index_u32].Channel);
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
    SPI_LOG("TX start: channel=%lu data=0x%02X",
            (unsigned long)Channel, (unsigned int)Data);

    SPI_Reg_Def_t *SPITx = NULL;

    uint32_t Timeout_u32 = 0U;
    uint8_t DummyRx_u8 = 0U;


    /*--------------------------------------------------
     * STEP 1: Get SPI peripheral
     *--------------------------------------------------*/

    SPITx = SPI_GetPeripheral(Channel);

    if (SPITx == NULL)
    {
        SPI_LOG("TX error: invalid channel=%lu", (unsigned long)Channel);
        return E_NOT_OK;
    }


    /*--------------------------------------------------
     * STEP 2: Disable SPI before configuring TSIZE
     *
     * SPE = 0 -> SPI disabled
     *--------------------------------------------------*/

    SPITx->SPI_CR1 &= ~SPI_CR1_SPE;


    /*--------------------------------------------------
     * STEP 3: Clear previous EOT flag
     *--------------------------------------------------*/

    SPITx->SPI_IFCR = SPI_IFCR_EOTC;


    /*--------------------------------------------------
     * STEP 4: Configure transfer size
     *
     * TSIZE = 1
     * One data frame = 8 bits
     *--------------------------------------------------*/

    SPITx->SPI_CR2 &= ~SPI_CR2_TSIZE_MASK;

    SPITx->SPI_CR2 |= 1U;


    /*--------------------------------------------------
     * STEP 5: Enable SPI peripheral
     *
     * SPE = 1
     *--------------------------------------------------*/

    SPITx->SPI_CR1 |= SPI_CR1_SPE;


    /*--------------------------------------------------
     * STEP 6: Start master transfer
     *
     * CSTART = 1
     *--------------------------------------------------*/

    SPITx->SPI_CR1 |= SPI_CR1_CSTART;


    /*--------------------------------------------------
     * STEP 7: Wait until TX FIFO is ready
     *
     * TXP = 1 -> TX FIFO can accept data
     *--------------------------------------------------*/

    Timeout_u32 = 0U;

    while ((SPITx->SPI_SR & SPI_SR_TXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            SPI_LOG("TX timeout waiting for TXP");
            return SPI_STATUS_TIMEOUT;
        }
    }

    *((volatile uint8_t *)&SPITx->SPI_TXDR) = Data;
    SPI_LOG("TX byte written");

    /*--------------------------------------------------
     * STEP 8: Wait until RX FIFO has received data
     *
     * RXP = 1 -> Received data available
     *--------------------------------------------------*/

    Timeout_u32 = 0U;

    while ((SPITx->SPI_SR & SPI_SR_RXP) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            SPI_LOG("TX timeout waiting for RXP");
            return SPI_STATUS_TIMEOUT;
        }
    }

    DummyRx_u8 = *((volatile uint8_t *)&SPITx->SPI_RXDR);


    /*--------------------------------------------------
     * STEP 9: Wait until transfer is complete
     *
     * EOT = 1 -> End Of Transfer
     *--------------------------------------------------*/

    Timeout_u32 = 0U;

    while ((SPITx->SPI_SR & SPI_SR_EOT) == 0U)
    {
        if (++Timeout_u32 >= SPI_TIMEOUT)
        {
            SPI_LOG("TX timeout waiting for EOT");
            return SPI_STATUS_TIMEOUT;
        }
    }


    /*--------------------------------------------------
     * STEP 10: Clear EOT flag
     *--------------------------------------------------*/

    SPITx->SPI_IFCR = SPI_IFCR_EOTC;


    /*--------------------------------------------------
     * STEP 11: Disable SPI after this transaction
     *
     * Allows TSIZE to be configured for the next call.
     *--------------------------------------------------*/

    SPITx->SPI_CR1 &= ~SPI_CR1_SPE;


    /* Avoid compiler warning */
    (void)DummyRx_u8;


    SPI_LOG("TX complete");
    return E_OK;
}

SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data)
{
    SPI_LOG("RX start: channel=%lu", (unsigned long)Channel);

    SPI_Reg_Def_t *SPIRx = NULL;
    uint32_t Timeout_u32 = 0U;

    /*--------------------------------------------------
     * STEP 1: Get SPI peripheral
     *--------------------------------------------------*/
    SPIRx = SPI_GetPeripheral(Channel);

    if ((SPIRx == NULL) || (Data == NULL))
    {
        SPI_LOG("RX error: invalid channel or null data pointer");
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
            SPI_LOG("RX timeout waiting for data");
            return SPI_STATUS_TIMEOUT;
        }
    }

    *Data = SPIRx->SPI_RXDR;
    SPI_LOG("RX complete: data=0x%02X", (unsigned int)*Data);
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
    SPI_LOG("CS high");
}

void SPI_CS_Low(void)
{
    GPIO_Handle_t GPIOHandle;

    GPIOHandle.pGPIOx = GPIOB;

    GPIOHandle.pGPIOx->BSRR = (1UL << (SPI_CS_PIN + 16U));
    SPI_LOG("CS low");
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