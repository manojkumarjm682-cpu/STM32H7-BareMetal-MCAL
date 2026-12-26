# SPI Driver — Chapter 5: SPI Configuration File

**Date:** 08-Sep-2026

## 1. Purpose of `spi_config.c`

`spi_config.c` contains the **actual configuration values** for the SPI peripheral.

The separation is:

```text
spi_types.h
    ↓
Defines configuration structure

spi_config.h
    ↓
Declares configuration object

spi_config.c
    ↓
Defines actual configuration values

spi.c
    ↓
Uses configuration during SPI_Init()
```

---

## 2. `SPI_ConfigType`

From `spi_types.h`:

```c
typedef struct
{
    SPI_ChannelType        Channel;
    SPI_ModeType           Mode;
    SPI_BaudRateType       BaudRate;
    SPI_ClockPolarityType  ClockPolarity;
    SPI_ClockPhaseType     ClockPhase;
    SPI_DataSizeType       DataSize;
    SPI_FirstBitType       FirstBit;

} SPI_ConfigType;
```

This structure describes **how the SPI peripheral should operate**.

---

## 3. `spi_config.h`

Declare the configuration object here:

```c
#ifndef SPI_CONFIG_H
#define SPI_CONFIG_H

#include "spi_types.h"

extern const SPI_ConfigType SPI_Config;

#endif /* SPI_CONFIG_H */
```

`extern` means:

> The configuration exists somewhere else; don't allocate it here.

---

## 4. `spi_config.c`

The actual configuration is defined here:

```c
#include "spi_config.h"

const SPI_ConfigType SPI_Config =
{
    .Channel       = SPI_CHANNEL_1,
    .Mode          = SPI_MODE_MASTER,
    .BaudRate      = SPI_BAUDRATE_DIV16,
    .ClockPolarity = SPI_CLOCK_POLARITY_LOW,
    .ClockPhase    = SPI_CLOCK_PHASE_1EDGE,
    .DataSize      = SPI_DATA_SIZE_8BIT,
    .FirstBit      = SPI_FIRSTBIT_MSB
};
```

---

## 5. What Each Value Means

```text
SPI_Config
    |
    +-- Channel       → Which SPI peripheral
    |
    +-- Mode          → Master / Slave
    |
    +-- BaudRate      → SPI clock prescaler
    |
    +-- ClockPolarity → CPOL
    |
    +-- ClockPhase    → CPHA
    |
    +-- DataSize      → Data frame size
    |
    +-- FirstBit      → MSB / LSB
```

The important point is that **`spi_config.c` does not directly modify registers**.

It only provides configuration data.

---

## 6. How `spi.c` Uses It

Later, `spi.c` will contain:

```c
void SPI_Init(const SPI_ConfigType *Config)
{
    /* Use Config->Mode */
    /* Use Config->BaudRate */
    /* Use Config->ClockPolarity */
    /* Use Config->ClockPhase */
    /* Use Config->DataSize */
    /* Use Config->FirstBit */
}
```

And the application/driver initialization can use:

```c
SPI_Init(&SPI_Config);
```

Flow:

```text
SPI_Config
     ↓
SPI_Init(&SPI_Config)
     ↓
Read configuration fields
     ↓
Configure SPI registers
```

---

## 7. Final File Structure

```text
SPI/
│
├── inc/
│   ├── spi.h
│   ├── spi_reg.h
│   ├── spi_types.h
│   └── spi_config.h
│
└── src/
    ├── spi.c
    └── spi_config.c
```

### Responsibility

| File           | Responsibility                        |
| -------------- | ------------------------------------- |
| `spi_types.h`  | Types, enums, configuration structure |
| `spi_config.h` | Configuration declaration             |
| `spi_config.c` | Actual configuration values           |
| `spi_reg.h`    | Register definitions and bit fields   |
| `spi.c`        | SPI driver implementation             |

---

## 8. Key Rule

Keep this separation:

```text
spi_config.c
     ↓
"What configuration do I want?"

spi.c
     ↓
"How do I apply that configuration to hardware?"

spi_reg.h
     ↓
"Where are the hardware registers and bit fields?"
```

That is enough for the configuration layer.
