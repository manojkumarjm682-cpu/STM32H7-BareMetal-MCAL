#ifndef SPI_REG_H
#define SPI_REG_H

#include<stdint.h>

/******************************************************************************
 *                              SPI Base Addresses
 *****************************************************************************/

#define SPI1_BASE_ADDRESS       (0x40013000UL)
#define SPI2_BASE_ADDRESS       (0x40003800UL)
#define SPI3_BASE_ADDRESS       (0x40003C00UL)

#define SPI4_BASE_ADDRESS       (0x40013400UL)
#define SPI5_BASE_ADDRESS       (0x40015000UL)
#define SPI6_BASE_ADDRESS       (0x58001400UL)

/******************************************************************************
 *                              SPI Regester Defination
 *****************************************************************************/

typedef struct
{
    volatile uint32_t SPI_CR1;       /* 0x00 SPI/I2S control register 1 */
    volatile uint32_t SPI_CR2;       /* 0x04 SPI control register 2 */
    volatile uint32_t SPI_CFG1;      /* 0x08 */
    volatile uint32_t SPI_CFG2;      /* 0x0C */
    volatile uint32_t SPI_IER;       /* 0x10 */
    volatile uint32_t SPI_SR;        /* 0x14 */
    volatile uint32_t SPI_IFCR;      /* 0x18 */
    uint32_t RESERVED0;              /* 0x1C */
    volatile uint32_t SPI_TXDR;      /* 0x20 */
    uint32_t RESERVED1[3];           /* 0x24 - 0x2C */
    volatile uint32_t SPI_RXDR;      /* 0x30 */
    uint32_t RESERVED2;              /* 0x34 */
    uint32_t RESERVED3;              /* 0x38 */
    uint32_t RESERVED4;              /* 0x3C */
    volatile uint32_t SPI_CRCPOLY;   /* 0x40 */
    volatile uint32_t SPI_TXCRC;     /* 0x44 */
    volatile uint32_t SPI_RXCRC;     /* 0x48 */
    volatile uint32_t SPI_UDRDR;     /* 0x4C */
    volatile uint32_t SPI_I2SCFGR;   /* 0x50 */
} SPI_Reg_Def_t;


/******************************************************************************
 *                              SPI peripheral Defination
 *****************************************************************************/

#define SPI1       ((SPI_Reg_Def_t *)SPI1_BASE_ADDRESS)
#define SPI2       ((SPI_Reg_Def_t *)SPI2_BASE_ADDRESS)
#define SPI3       ((SPI_Reg_Def_t *)SPI3_BASE_ADDRESS)

#define SPI4       ((SPI_Reg_Def_t *)SPI4_BASE_ADDRESS)
#define SPI5       ((SPI_Reg_Def_t *)SPI5_BASE_ADDRESS)
#define SPI6       ((SPI_Reg_Def_t *)SPI6_BASE_ADDRESS)


#endif
