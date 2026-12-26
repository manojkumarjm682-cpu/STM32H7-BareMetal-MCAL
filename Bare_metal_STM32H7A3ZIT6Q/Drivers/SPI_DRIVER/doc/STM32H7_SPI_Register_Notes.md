# STM32H7 SPI Register Notes — SPI1 Bare-Metal Development

**Target MCU:** STM32H7A3A3ZITBQ  
**Peripheral under development:** SPI1  
**Programming approach:** Bare-metal, register-level C (no HAL)  
**Current test goal:** SPI1 master, full-duplex, 8-bit, Mode 0, polling, external MOSI-to-MISO loopback

> These notes consolidate the SPI register topics covered so far. Always cross-check the exact register descriptions and reserved bits against the reference manual revision used for your MCU: **RM0455, STM32H7A3/B3 and H7B0 reference manual**.

---

## 1. SPI1 register map

SPI1 base address:

```c
#define SPI1_BASE_ADDR    (0x40013000UL)
```

| Register | Offset | Address |
|---|---:|---:|
| SPI_CR1 | `0x00` | `0x40013000` |
| SPI_CR2 | `0x04` | `0x40013004` |
| SPI_CFG1 | `0x08` | `0x40013008` |
| SPI_CFG2 | `0x0C` | `0x4001300C` |
| SPI_IER | `0x10` | `0x40013010` |
| SPI_SR | `0x14` | `0x40013014` |
| SPI_IFCR | `0x18` | `0x40013018` |
| SPI_TXDR | `0x20` | `0x40013020` |
| SPI_RXDR | `0x30` | `0x40013030` |

Use the exact offsets from RM0455 when defining the register structure. Do not assume that a register layout from another STM32 family is identical.

Example register structure:

```c
typedef struct
{
    volatile uint32_t SPI_CR1;       /* 0x00 */
    volatile uint32_t SPI_CR2;       /* 0x04 */
    volatile uint32_t SPI_CFG1;      /* 0x08 */
    volatile uint32_t SPI_CFG2;      /* 0x0C */
    volatile uint32_t SPI_IER;       /* 0x10 */
    volatile const uint32_t SPI_SR;  /* 0x14: status register */
    volatile uint32_t SPI_IFCR;      /* 0x18 */
    uint32_t RESERVED0;              /* 0x1C */
    volatile uint32_t SPI_TXDR;      /* 0x20 */
    uint32_t RESERVED1[3];           /* 0x24..0x2C */
    volatile uint32_t SPI_RXDR;      /* 0x30 */
} SPI_Reg_Def_t;
```

**Structure warning:** This is a register-map illustration, not a substitute for checking every offset and access type in RM0455. In particular, confirm the access width and whether each status/data register should be declared read-only or write-only in your project.

---

## 2. SPI_CR1 — control register 1

**Address:** `SPI1_BASE_ADDR + 0x00`

CR1 contains the SPI enable control and several operating controls. The two bits relevant to the current master-mode setup are:

| Bit | Field | Meaning | Current target |
|---:|---|---|---:|
| 0 | SPE | SPI peripheral enable | `0` while configuring; `1` to enable |
| 12 | SSI | Internal slave-select level when software slave management is used | `1` |

### SPE — SPI enable

- `SPE = 0`: SPI peripheral disabled. Configure the SPI while disabled.
- `SPE = 1`: SPI peripheral enabled.

Keep SPI disabled while changing configuration fields that require the peripheral to be disabled.

### SSI — internal slave-select level

When software slave management is selected using `CFG2.SSM = 1`, SSI supplies the internal slave-select level.

For the intended master configuration, set `SSI = 1` before enabling SPI. If the internal SS level is low, a mode fault can occur and hardware can clear the `MASTER` bit.

```c
/* Disable SPI before configuration */
SPITx->SPI_CR1 = 0U;

/* Set internal SS level high for software slave management */
SPITx->SPI_CR1 |= (1U << 12);

/* Enable SPI only after the configuration is complete */
SPITx->SPI_CR1 |= (1U << 0);
```

Do not set `SPE` early in the initialization sequence.

---

## 3. SPI_CFG1 — configuration register 1

**Address:** `SPI1_BASE_ADDR + 0x08`

CFG1 configures the data-frame size, FIFO threshold, DMA requests and master baud-rate prescaler.

### 3.1 DSIZE[4:0] — data size, bits 4:0

DSIZE specifies the number of bits in one SPI data frame. The encoding is **data-frame width minus one**.

| Data frame | DSIZE binary | DSIZE decimal |
|---:|---:|---:|
| 4-bit | `00011` | 3 |
| 5-bit | `00100` | 4 |
| 6-bit | `00101` | 5 |
| 7-bit | `00110` | 6 |
| 8-bit | `00111` | 7 |
| 9-bit | `01000` | 8 |
| 10-bit | `01001` | 9 |
| 11-bit | `01010` | 10 |
| 12-bit | `01011` | 11 |
| 13-bit | `01100` | 12 |
| 14-bit | `01101` | 13 |
| 15-bit | `01110` | 14 |
| 16-bit | `01111` | 15 |
| 32-bit | `11111` | 31 |

The encodings `00000`, `00001` and `00010` are not used for valid frame sizes in the DSIZE table.

Recommended enum: enum values directly represent the hardware field encoding.

```c
/* SPI Data Size - CFG1.DSIZE[4:0]
 * Encoding = number of bits per data frame - 1.
 */
typedef enum
{
    SPI_DATA_SIZE_4BIT  = 3U,   /* 00011: 4-bit data frame */
    SPI_DATA_SIZE_5BIT  = 4U,   /* 00100: 5-bit data frame */
    SPI_DATA_SIZE_6BIT  = 5U,   /* 00101: 6-bit data frame */
    SPI_DATA_SIZE_7BIT  = 6U,   /* 00110: 7-bit data frame */
    SPI_DATA_SIZE_8BIT  = 7U,   /* 00111: 8-bit data frame */
    SPI_DATA_SIZE_9BIT  = 8U,   /* 01000: 9-bit data frame */
    SPI_DATA_SIZE_10BIT = 9U,   /* 01001: 10-bit data frame */
    SPI_DATA_SIZE_11BIT = 10U,  /* 01010: 11-bit data frame */
    SPI_DATA_SIZE_12BIT = 11U,  /* 01011: 12-bit data frame */
    SPI_DATA_SIZE_13BIT = 12U,  /* 01100: 13-bit data frame */
    SPI_DATA_SIZE_14BIT = 13U,  /* 01101: 14-bit data frame */
    SPI_DATA_SIZE_15BIT = 14U,  /* 01110: 15-bit data frame */
    SPI_DATA_SIZE_16BIT = 15U   /* 01111: 16-bit data frame */
} SPI_DataSizeType;
```

For an 8-bit frame, write `7` to DSIZE, not `8`.

### 3.2 FTHLV[3:0] — FIFO threshold, bits 8:5

FTHLV selects the FIFO threshold in data frames.

| FTHLV binary | Field value | Threshold |
|---|---:|---:|
| `0000` | 0 | 1 data frame |
| `0001` | 1 | 2 data frames |
| `0010` | 2 | 3 data frames |
| `0011` | 3 | 4 data frames |
| `0100` | 4 | 5 data frames |
| `0101` | 5 | 6 data frames |
| `0110` | 6 | 7 data frames |
| `0111` | 7 | 8 data frames |
| `1000` | 8 | 9 data frames |
| `1001` | 9 | 10 data frames |
| `1010` | 10 | 11 data frames |
| `1011` | 11 | 12 data frames |
| `1100` | 12 | 13 data frames |
| `1101` | 13 | 14 data frames |
| `1110` | 14 | 15 data frames |
| `1111` | 15 | 16 data frames |

Recommended enum:

```c
/* SPI FIFO Threshold - CFG1.FTHLV[3:0]
 * Field encoding 0 selects 1 frame; encoding 15 selects 16 frames.
 */
typedef enum
{
    SPI_FIFO_THRESHOLD_1_DATA  = 0U,  /* 0000: 1 data frame */
    SPI_FIFO_THRESHOLD_2_DATA  = 1U,  /* 0001: 2 data frames */
    SPI_FIFO_THRESHOLD_3_DATA  = 2U,  /* 0010: 3 data frames */
    SPI_FIFO_THRESHOLD_4_DATA  = 3U,  /* 0011: 4 data frames */
    SPI_FIFO_THRESHOLD_5_DATA  = 4U,  /* 0100: 5 data frames */
    SPI_FIFO_THRESHOLD_6_DATA  = 5U,  /* 0101: 6 data frames */
    SPI_FIFO_THRESHOLD_7_DATA  = 6U,  /* 0110: 7 data frames */
    SPI_FIFO_THRESHOLD_8_DATA  = 7U,  /* 0111: 8 data frames */
    SPI_FIFO_THRESHOLD_9_DATA  = 8U,  /* 1000: 9 data frames */
    SPI_FIFO_THRESHOLD_10_DATA = 9U,  /* 1001: 10 data frames */
    SPI_FIFO_THRESHOLD_11_DATA = 10U, /* 1010: 11 data frames */
    SPI_FIFO_THRESHOLD_12_DATA = 11U, /* 1011: 12 data frames */
    SPI_FIFO_THRESHOLD_13_DATA = 12U, /* 1100: 13 data frames */
    SPI_FIFO_THRESHOLD_14_DATA = 13U, /* 1101: 14 data frames */
    SPI_FIFO_THRESHOLD_15_DATA = 14U, /* 1110: 15 data frames */
    SPI_FIFO_THRESHOLD_16_DATA = 15U  /* 1111: 16 data frames */
} SPI_FifoThresholdType;
```

For the initial one-frame polling experiment, a threshold of one frame is a straightforward starting point. For FIFO/interrupt/DMA operation, select the threshold with reference to the data access width, data size and FIFO behaviour described in RM0455. Do not assume one threshold is optimal for every transfer method.

### 3.3 RXDMAEN and TXDMAEN

| Bit | Field | Meaning | Current target |
|---:|---|---|---:|
| 14 | RXDMAEN | Enable DMA requests for RX | `0` |
| 15 | TXDMAEN | Enable DMA requests for TX | `0` |

For the first polling-based loopback test, DMA is not being used, so both request-enable bits remain zero.

### 3.4 MBR[2:0] — master baud-rate prescaler, bits 30:28

MBR selects the SPI clock prescaler.

| MBR binary | Enum value | Prescaler |
|---|---:|---:|
| `000` | 0 | kernel clock / 2 |
| `001` | 1 | kernel clock / 4 |
| `010` | 2 | kernel clock / 8 |
| `011` | 3 | kernel clock / 16 |
| `100` | 4 | kernel clock / 32 |
| `101` | 5 | kernel clock / 64 |
| `110` | 6 | kernel clock / 128 |
| `111` | 7 | kernel clock / 256 |

Recommended enum:

```c
/* SPI Master Baud Rate - CFG1.MBR[2:0] */
typedef enum
{
    SPI_BAUDRATE_DIV2   = 0U, /* 000: SPI kernel clock / 2 */
    SPI_BAUDRATE_DIV4   = 1U, /* 001: SPI kernel clock / 4 */
    SPI_BAUDRATE_DIV8   = 2U, /* 010: SPI kernel clock / 8 */
    SPI_BAUDRATE_DIV16  = 3U, /* 011: SPI kernel clock / 16 */
    SPI_BAUDRATE_DIV32  = 4U, /* 100: SPI kernel clock / 32 */
    SPI_BAUDRATE_DIV64  = 5U, /* 101: SPI kernel clock / 64 */
    SPI_BAUDRATE_DIV128 = 6U, /* 110: SPI kernel clock / 128 */
    SPI_BAUDRATE_DIV256 = 7U  /* 111: SPI kernel clock / 256 */
} SPI_BaudRateType;
```

The SCK frequency is:

```text
SPI_SCK_frequency = SPI_kernel_clock / selected_prescaler
```

The SPI kernel clock must be determined from the RCC clock-source selection and clock-tree configuration. Do not automatically assume it equals the APB2 clock.

### 3.5 CFG1 field programming pattern

```c
/* DSIZE[4:0] */
SPITx->SPI_CFG1 &= ~(0x1FU << 0);
SPITx->SPI_CFG1 |=
    (((uint32_t)SPI_Config[Index_u32].DataSize & 0x1FU) << 0);

/* FTHLV[3:0] */
SPITx->SPI_CFG1 &= ~(0x0FU << 5);
SPITx->SPI_CFG1 |=
    (((uint32_t)SPI_Config[Index_u32].FifoThreshold & 0x0FU) << 5);

/* Disable RX and TX DMA requests for polling */
SPITx->SPI_CFG1 &= ~((1U << 14) | (1U << 15));

/* MBR[2:0] */
SPITx->SPI_CFG1 &= ~(0x07U << 28);
SPITx->SPI_CFG1 |=
    (((uint32_t)SPI_Config[Index_u32].BaudRate & 0x07U) << 28);
```

---

## 4. SPI_CFG2 — configuration register 2

**Address:** `SPI1_BASE_ADDR + 0x0C`

CFG2 controls the SPI communication mode, master/slave selection, bit order, clock polarity/phase and slave-select handling.

### Fields used in the current configuration

| Bit(s) | Field | Meaning | Current target |
|---:|---|---|---:|
| 18:17 | COMM[1:0] | Communication direction/mode selection | `00` full duplex |
| 22 | MASTER | Master selection | `1` master |
| 23 | LSBFRST | Bit order | `0` MSB first |
| 24 | CPHA | Clock phase | `0` first edge |
| 25 | CPOL | Clock polarity | `0` clock idle low |
| 26 | SSM | Software slave management | `1` software management |
| 29 | SSOE | SS output enable | `0` not using hardware SS output |

### 4.1 COMM[1:0] — communication mode

For the current full-duplex configuration, use `COMM[1:0] = 00`.

The field must be programmed according to the exact communication mode table in RM0455. Do not change it based on encodings from another STM32 family.

### 4.2 MASTER — master selection

- `MASTER = 1`: master mode.
- `MASTER = 0`: slave mode.

For this project, the target is master mode.

**Important debugging point:** If the SPI detects a mode fault, hardware can clear the MASTER bit. With software slave management (`SSM = 1`), set the internal SS level (`CR1.SSI = 1`) before enabling the peripheral. Check `SR.MODF` if MASTER unexpectedly returns to zero.

### 4.3 LSBFRST — bit order

- `LSBFRST = 0`: MSB transmitted/received first.
- `LSBFRST = 1`: LSB transmitted/received first.

Current target: MSB first.

### 4.4 CPOL and CPHA — SPI clock mode

For **SPI Mode 0**:

| Field | Value | Meaning |
|---|---:|---|
| CPOL | 0 | SCK is low when idle |
| CPHA | 0 | Data is captured on the first clock edge |

The four conventional modes are:

| SPI mode | CPOL | CPHA |
|---|---:|---:|
| Mode 0 | 0 | 0 |
| Mode 1 | 0 | 1 |
| Mode 2 | 1 | 0 |
| Mode 3 | 1 | 1 |

Current target: Mode 0.

### 4.5 SSM and SSOE — slave-select management

- `SSM = 1`: software slave management.
- `SSOE = 0`: do not enable the peripheral's hardware SS output function for this configuration.

With SSM enabled, set `CR1.SSI = 1` for the intended master configuration. The SSI bit is in CR1, not CFG2.

### 4.6 CFG2 programming pattern

```c
/* Keep SPI disabled before configuring CFG2 */
SPITx->SPI_CR1 = 0U;

/* Start from a known CFG2 value */
SPITx->SPI_CFG2 = 0U;

/* Full duplex: COMM[1:0] = 00 */
SPITx->SPI_CFG2 &= ~(0x03U << 17);

/* Master mode: MASTER bit 22 = 1 */
SPITx->SPI_CFG2 |= (1U << 22);

/* MSB first: LSBFRST bit 23 = 0 */
SPITx->SPI_CFG2 &= ~(1U << 23);

/* SPI Mode 0: CPHA = 0, CPOL = 0 */
SPITx->SPI_CFG2 &= ~((1U << 24) | (1U << 25));

/* Software slave management */
SPITx->SPI_CFG2 |= (1U << 26);

/* Hardware SS output disabled */
SPITx->SPI_CFG2 &= ~(1U << 29);

/* Software-managed internal SS level high */
SPITx->SPI_CR1 |= (1U << 12);
```

Expected CFG2 value for only the selected bits above:

```c
#define SPI_CFG2_EXPECTED_VALUE    (0x04400000U)
```

Breakdown:

```text
Bit 29       = 0
Bit 26       = 1  -> 0x04000000
Bit 25       = 0
Bit 24       = 0
Bit 23       = 0
Bit 22       = 1  -> 0x00400000
Bits 18:17   = 00

Expected CFG2 = 0x04400000
```

This expected value assumes all other CFG2 fields are zero. If other fields are intentionally configured, the complete register value will differ.

---

## 5. SPI_CR2 — control register 2

**Address:** `SPI1_BASE_ADDR + 0x04`

CR2 includes the transfer-size field `TSIZE`.

### TSIZE

TSIZE specifies the number of data frames in a transfer, subject to the transfer procedure described in RM0455.

For the current initialization, CR2 is cleared:

```c
SPITx->SPI_CR2 = 0U;
```

This leaves TSIZE at zero. The transfer code must program TSIZE according to the intended transfer length and the SPI transfer procedure before starting the transfer. Do not assume that setting TSIZE to zero means “send one frame”; confirm the zero-length/undetermined-size behaviour in RM0455 before implementing the transfer routine.

---

## 6. SPI_IER — interrupt enable register

**Address:** `SPI1_BASE_ADDR + 0x10`

IER controls which SPI events generate interrupt requests.

For the initial polling implementation, interrupts are not used:

```c
SPITx->SPI_IER = 0U;
```

Keep IER disabled until the polling transfer works. Later, enable only the specific interrupt sources required by the selected transfer method and handle their status flags as described in RM0455.

---

## 7. SPI_SR — status register

**Address:** `SPI1_BASE_ADDR + 0x14`

SR reports the current SPI status and event/error flags. It is read during polling and debugging.

One important flag for the current MASTER-bit issue is:

| Bit | Field | Why it matters |
|---:|---|---|
| 9 | MODF | Mode-fault status; investigate this if hardware clears MASTER |

Check the exact flag-clearing sequence in RM0455. Some status flags have specific clear sequences involving reads and/or writes to control registers. Do not clear status flags by writing arbitrary values to SR.

---

## 8. SPI_IFCR — interrupt flag clear register

**Address:** `SPI1_BASE_ADDR + 0x18`

IFCR is used to clear selected SPI status flags that are cleared through this register.

Avoid blindly writing:

```c
SPITx->SPI_IFCR = 0xFFFFFFFFU;
```

Instead, write only the documented clear bit(s) for the flag(s) you intend to clear. Confirm each IFCR bit and its corresponding SR flag in RM0455.

---

## 9. SPI_TXDR and SPI_RXDR — transmit and receive data registers

| Register | Address | Purpose |
|---|---:|---|
| TXDR | `0x40013020` | Write transmit data |
| RXDR | `0x40013030` | Read received data |

In a full-duplex SPI transfer, transmitted and received data are simultaneous: sending a frame also clocks a frame into the receive path. For an external loopback test, connect MOSI to MISO and compare the received frame with the transmitted frame.

Before implementing the polling routine, identify the exact TX-ready and RX-ready status flags and the required data-register access width from RM0455. Match the access width to the configured DSIZE and the FIFO threshold strategy.

---

## 10. Current configuration data model

The configuration structure should carry the settings used by initialization. Example only; add the `FifoThreshold` member if it is not already present in your project.

```c
typedef struct
{
    SPI_ChannelType          Channel;
    SPI_ModeType             Mode;
    SPI_BaudRateType         BaudRate;
    SPI_ClockPolarityType    ClockPolarity;
    SPI_ClockPhaseType       ClockPhase;
    SPI_DataSizeType         DataSize;
    SPI_FirstBitType         FirstBit;
    SPI_FifoThresholdType    FifoThreshold;
} SPI_ConfigType;
```

Example configuration:

```c
const SPI_ConfigType SPI_Config[] =
{
    {
        .Channel       = SPI_CHANNEL_1,
        .Mode          = SPI_MODE_MASTER,
        .BaudRate      = SPI_BAUDRATE_DIV16,
        .ClockPolarity = SPI_CLOCK_POLARITY_LOW,
        .ClockPhase    = SPI_CLOCK_PHASE_1EDGE,
        .DataSize      = SPI_DATA_SIZE_8BIT,
        .FirstBit      = SPI_FIRSTBIT_MSB,
        .FifoThreshold = SPI_FIFO_THRESHOLD_1_DATA
    }
};

const uint8_t SPI_NumberOfChannels = 1U;
```

The enum types and member names above should be aligned with the actual declarations in your source code.

---

## 11. Initialization sequence covered so far

The safe high-level order for the current setup is:

1. Enable the SPI1 peripheral clock through RCC.
2. Get the correct SPI register base pointer and verify it is not `NULL`.
3. Disable SPI (`CR1.SPE = 0`).
4. Configure CFG1: DSIZE, FTHLV, DMA request enables and MBR.
5. Configure CFG2: COMM, MASTER, bit order, CPOL, CPHA, SSM and SSOE.
6. Set `CR1.SSI = 1` when using software slave management in this master configuration.
7. Configure CR2/TSIZE as required by the transfer procedure.
8. Keep IER disabled for polling.
9. Clear only the required status flags using the documented mechanism.
10. Configure GPIO alternate functions and electrical settings for the selected SPI pins.
11. Enable SPI (`CR1.SPE = 1`) after configuration is complete.

The exact order of status-flag clearing and transfer-size setup must follow the RM0455 procedure for the chosen transfer mode.

---

## 12. Current debugging checkpoint: MASTER bit 22 does not stay set

Observed symptom:

- `CFG2.SSM` bit 26 reads as `1`.
- `CFG2.MASTER` bit 22 reads as `0`.
- CFG2 was observed as `0x04000000`.

First test this in isolation while SPI is disabled:

```c
volatile uint32_t cfg2_readback;

/* Confirm SPI is disabled */
SPITx->SPI_CR1 = 0U;

/* Set only MASTER */
SPITx->SPI_CFG2 = (1U << 22);
cfg2_readback = SPITx->SPI_CFG2;  /* Expected: 0x00400000U */

/* Add software slave management */
SPITx->SPI_CFG2 |= (1U << 26);
cfg2_readback = SPITx->SPI_CFG2;  /* Expected: 0x04400000U */

/* Set SSI high in CR1 */
SPITx->SPI_CR1 |= (1U << 12);
```

Place a breakpoint immediately after each readback.

### How to interpret the result

- If MASTER reads as `1` immediately after the first write but later becomes `0`, another initialization step or hardware event is changing it. Search for every write to CFG2 and check `SR.MODF`.
- If MASTER reads as `0` immediately after writing only bit 22, verify the actual `SPITx` address, the CFG2 structure offset (`0x0C`), that the register member is `volatile`, and that the SPI1 clock is enabled.
- If the debugger is showing the absolute address, verify that the watched address is exactly `0x4001300C`.
- Confirm that `CR1.SPE` is zero during configuration.
- Set `CR1.SSI = 1` before enabling the peripheral when using `SSM = 1`.

Do not assume the issue is fixed until the readback confirms MASTER remains set and the mode-fault status is understood.

---

## 13. Current target register settings summary

| Register | Field | Target setting |
|---|---|---|
| CR1 | SPE | `0` during setup; `1` to enable |
| CR1 | SSI | `1` with SSM software management |
| CFG1 | DSIZE | `00111` for 8-bit frames |
| CFG1 | FTHLV | `0000` for 1-frame threshold |
| CFG1 | RXDMAEN | `0` |
| CFG1 | TXDMAEN | `0` |
| CFG1 | MBR | `011` for kernel clock / 16 |
| CFG2 | COMM | `00` full duplex |
| CFG2 | MASTER | `1` master |
| CFG2 | LSBFRST | `0` MSB first |
| CFG2 | CPHA | `0` |
| CFG2 | CPOL | `0` |
| CFG2 | SSM | `1` software slave management |
| CFG2 | SSOE | `0` |
| CR2 | TSIZE | Set for the intended transfer according to RM0455 |
| IER | Interrupt enables | `0` for initial polling |
| IFCR | Clear flags | Only documented flag-clear bits |

**Next development checkpoint:** Confirm the CFG2 MASTER/SSM/SSI configuration and the MODF status in the debugger. Then proceed to the RCC clock source and GPIO alternate-function configuration, followed by the polling transfer and external loopback test.
