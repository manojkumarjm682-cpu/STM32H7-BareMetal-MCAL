STEP 1 : How come we can chose the which GPIO it is like GPIO A or B or any other things 

![alt text](image-4.png)

# STM32H7A3 – SPI1 GPIO Pin Configuration

## 1. Overview

Before configuring the SPI1 peripheral, we must configure the GPIO pins connected to SPI1.

**Microcontroller:** STM32H7A3A3ZITBQ

**SPI Peripheral:** SPI1

### 1.1 SPI1 Pin Mapping

| GPIO Pin | SPI1 Signal | Alternate Function |
|---|---|---|
| PA5 | SPI1_SCK | AF5 |
| PA6 | SPI1_MISO | AF5 |
| PA7 | SPI1_MOSI | AF5 |

**Pin naming convention:**

- `P` = GPIO Port
- `A` = GPIO Port A
- `5` = Pin number 5

Therefore, PA5, PA6 and PA7 belong to GPIOA.

### 1.2 How to Identify the GPIO Pins

Refer to the STM32H7A3 datasheet:

1. Open the datasheet.
2. Search for the SPI1 signal names.
3. Find the corresponding GPIO pin names.
4. Check the alternate function number.

For our configuration:

- SPI1_SCK = PA5
- SPI1_MISO = PA6
- SPI1_MOSI = PA7
- Alternate Function = AF5

---

## 2. GPIO Registers Required

| Register | Purpose | Bits per pin |
|---|---|---|
| MODER | Select GPIO operating mode | 2 bits |
| OTYPER | Select output type | 1 bit |
| OSPEEDR | Configure output speed | 2 bits |
| PUPDR | Configure pull-up/pull-down | 2 bits |
| AFRL | Configure alternate function for pins 0–7 | 4 bits |
| AFRH | Configure alternate function for pins 8–15 | 4 bits |

For SPI1, we use PA5, PA6 and PA7. Therefore, we configure AFRL, not AFRH.

---

## 3. GPIO Clock Enable

GPIO peripheral clocks must be enabled before accessing GPIO registers.

We enable the clocks at the beginning of `main()`:

```c
int main(void)
{
    /* Enable GPIO clocks */
    GPIOA_PCLK_EN();
    GPIOB_PCLK_EN();
    GPIOC_PCLK_EN();
    GPIOD_PCLK_EN();

    /* Other initialization */
}
```

For STM32H7A3, GPIO port clocks are controlled through RCC AHB4.

GPIOA clock enable is controlled by bit 0 of RCC_AHB4ENR.

Since GPIOA is already enabled in `main()`, we do not need to enable it again inside SPI_GPIO_Init().

---

# 4. GPIO Configuration Registers

## 4.1 GPIOx_MODER – Mode Register

### Purpose

MODER selects the operating mode of a GPIO pin.

Each GPIO pin uses two bits in MODER.

### Mode Encoding

| Bit value | Mode | Description |
|---|---|---|
| 00 | Input | Pin operates as digital input |
| 01 | Output | Pin operates as general-purpose output |
| 10 | Alternate Function | Pin is controlled by a peripheral |
| 11 | Analog | Pin operates in analog mode |

### Why Alternate Function for SPI?

Our PA5, PA6 and PA7 pins must communicate with the SPI1 peripheral.

Therefore, we configure all three pins in Alternate Function mode.

Required value = `10`.

### Bit Positions

| GPIO Pin | MODER bits |
|---|---|
| PA5 | 11:10 |
| PA6 | 13:12 |
| PA7 | 15:14 |

### Configuration Code

```c
/* Clear existing mode configuration */

GPIOA->MODER &= ~((3U << 10U) |
                  (3U << 12U) |
                  (3U << 14U));

/* Configure PA5, PA6 and PA7 as Alternate Function */

GPIOA->MODER |=  ((2U << 10U) |
                  (2U << 12U) |
                  (2U << 14U));
```

### Expected Register Value

Selected field mask:

```c
0x0000FC00U
```

Expected masked value:

```c
0x0000A800U
```

### Important Concept

Why do we clear the register field before setting it?

```c
REGISTER &= ~MASK;
REGISTER |= VALUE;
```

The clear operation removes the previous configuration.

The set operation writes the required configuration.

Using only OR may not work when the previous register field contains different bit values.

---

## 4.2 GPIOx_OTYPER – Output Type Register

### Purpose

OTYPER selects the electrical output type of a GPIO pin.

Unlike MODER, OTYPER uses only one bit per pin.

### Output Type Encoding

| Bit value | Output type | Description |
|---|---|---|
| 0 | Push-pull | Drives both HIGH and LOW |
| 1 | Open-drain | Drives LOW or releases the output |

### Push-pull

Push-pull output can actively drive the signal HIGH and LOW.

### Open-drain

Open-drain output can actively drive LOW but requires a pull-up to produce HIGH.

### Why Push-pull for SPI?

SPI signals normally use push-pull output drivers.

For our SPI1 configuration:

- PA5 – SCK
- PA6 – MISO
- PA7 – MOSI

We select push-pull for all three pins.

### Bit Positions

| GPIO Pin | OTYPER bit |
|---|---|
| PA5 | 5 |
| PA6 | 6 |
| PA7 | 7 |

### Configuration Code

```c
/* Clear the output type bits */
/* 0 = Push-pull */

GPIOA->OTYPER &= ~((1U << 5U) |
                   (1U << 6U) |
                   (1U << 7U));
```

### Expected Register Value

Selected field mask:

```c
0x000000E0U
```

Expected masked value:

```c
0x00000000U
```

### Important Concept

MODER uses two bits per pin because it supports four operating modes.

OTYPER uses one bit per pin because it supports only two output types.

---

## 4.3 GPIOx_OSPEEDR – Output Speed Register

### Purpose

OSPEEDR controls the output transition characteristics of a GPIO pin.

It determines how quickly the output signal transitions between LOW and HIGH.

### Speed Encoding

| Bit value | Configuration |
|---|---|
| 00 | Low speed |
| 01 | Medium speed |
| 10 | High speed |
| 11 | Very high speed |

### Bit Positions

| GPIO Pin | OSPEEDR bits |
|---|---|
| PA5 | 11:10 |
| PA6 | 13:12 |
| PA7 | 15:14 |

### SPI1 Configuration

For the initial SPI loopback test, we select very high speed for all three pins.

Very high speed = `11`.

### Configuration Code

```c
/* Clear existing speed configuration */

GPIOA->OSPEEDR &= ~((3U << 10U) |
                    (3U << 12U) |
                    (3U << 14U));

/* Configure very high speed */

GPIOA->OSPEEDR |=  ((3U << 10U) |
                    (3U << 12U) |
                    (3U << 14U));
```

### Expected Register Value

Selected field mask:

```c
0x0000FC00U
```

Expected masked value:

```c
0x0000FC00U
```

### Important Concept

OSPEEDR does not directly configure the SPI clock frequency.

- SPI baud-rate prescaler determines the SPI clock frequency.
- OSPEEDR controls GPIO output transition characteristics.

---

## 4.4 GPIOx_PUPDR – Pull-up/Pull-down Register

### Purpose

PUPDR configures the internal pull-up or pull-down resistor for a GPIO pin.

Each pin uses two bits.

### Configuration Encoding

| Bit value | Configuration |
|---|---|
| 00 | No pull-up / pull-down |
| 01 | Pull-up |
| 10 | Pull-down |
| 11 | Reserved |

### Why Pull-up/Pull-down?

When a digital input is not actively driven, its voltage can become undefined.

Pull-up and pull-down resistors help establish a defined logic level.

### Bit Positions

| GPIO Pin | PUPDR bits |
|---|---|
| PA5 | 11:10 |
| PA6 | 13:12 |
| PA7 | 15:14 |

### SPI1 Configuration

For our initial SPI loopback test, we select no internal pull-up or pull-down.

Required value = `00`.

### Configuration Code

```c
/* Clear existing pull configuration */

GPIOA->PUPDR &= ~((3U << 10U) |
                  (3U << 12U) |
                  (3U << 14U));

/* Configure no pull-up / pull-down */

GPIOA->PUPDR |=  ((0U << 10U) |
                  (0U << 12U) |
                  (0U << 14U));
```

### Expected Register Value

Selected field mask:

```c
0x0000FC00U
```

Expected masked value:

```c
0x00000000U
```

---

## 4.5 GPIOx_AFR – Alternate Function Register

### Purpose

AFR selects which peripheral function is connected to a GPIO pin when the pin is configured in Alternate Function mode.

There are two alternate function registers:

| Register | Pins |
|---|---|
| AFRL | 0–7 |
| AFRH | 8–15 |

Each pin uses four bits.

### Alternate Function Encoding

The alternate function number is encoded using four bits.

For SPI1, our pins require AF5.

AF5 = `0101`.

### Bit Positions

| GPIO Pin | Register | Bit positions | AF |
|---|---|---|---|
| PA5 | AFRL | 23:20 | AF5 |
| PA6 | AFRL | 27:24 | AF5 |
| PA7 | AFRL | 31:28 | AF5 |

### Configuration Code

```c
uint32_t pin;
uint32_t regIndex;
uint32_t regPos;

pin = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;

regIndex = pin / 8U;
regPos   = (pin % 8U) * 4U;

/* Clear existing alternate function */

pGPIOHandle->pGPIOx->AFR[regIndex] &=
    ~(0xFU << regPos);

/* Configure alternate function */

pGPIOHandle->pGPIOx->AFR[regIndex] |=
    ((uint32_t)pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode
     << regPos);
```

### Expected AFRL Value

For PA5, PA6 and PA7, all configured as AF5:

```c
0x55500000U
```

---

# 5. Complete SPI1 GPIO Configuration

### Required Configuration

| Parameter | PA5 | PA6 | PA7 |
|---|---|---|---|
| Peripheral | SPI1 | SPI1 | SPI1 |
| Function | SCK | MISO | MOSI |
| Mode | AF | AF | AF |
| Alternate function | AF5 | AF5 | AF5 |
| Output type | Push-pull | Push-pull | Push-pull |
| Speed | Very high | Very high | Very high |
| Pull configuration | No pull | No pull | No pull |

### SPI_GPIO_Init()

```c
static void SPI_GPIO_Init(SPI_ChannelType Channel)
{
    GPIO_Handle_t GPIOHandle;

    switch (Channel)
    {
        case SPI_CHANNEL_1:

            GPIOHandle.pGPIOx = GPIOA;

            GPIOHandle.GPIO_PinConfig.GPIO_PinMode =
                GPIO_MODE_ALTFN;

            GPIOHandle.GPIO_PinConfig.GPIO_PinAltFunMode =
                GPIO_AF5;

            GPIOHandle.GPIO_PinConfig.GPIO_PinOPType =
                GPIO_OP_TYPE_PP;

            GPIOHandle.GPIO_PinConfig.GPIO_PinPuPdControl =
                GPIO_NO_PUPD;

            GPIOHandle.GPIO_PinConfig.GPIO_PinSpeed =
                GPIO_SPEED_VERYHIGH;

            /* Configure PA5 - SPI1_SCK */

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_5;

            GPIO_Init(&GPIOHandle);

            /* Configure PA6 - SPI1_MISO */

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_6;

            GPIO_Init(&GPIOHandle);

            /* Configure PA7 - SPI1_MOSI */

            GPIOHandle.GPIO_PinConfig.GPIO_PinNumber =
                GPIO_PIN_7;

            GPIO_Init(&GPIOHandle);

            break;

        default:
            break;
    }
}
```

---

# 6. Expected Register Values

After configuring PA5, PA6 and PA7, the relevant register fields should contain:

| Register | Mask | Expected masked value |
|---|---|---|
| MODER | 0x0000FC00 | 0x0000A800 |
| OTYPER | 0x000000E0 | 0x00000000 |
| OSPEEDR | 0x0000FC00 | 0x0000FC00 |
| PUPDR | 0x0000FC00 | 0x00000000 |
| AFRL | 0xFFF00000 | 0x55500000 |

These values can be verified using the debugger.

---

# 7. Important Learning Points

1. MODER selects the operating mode of a GPIO pin.
2. OTYPER selects push-pull or open-drain output.
3. OSPEEDR controls output transition characteristics.
4. PUPDR configures internal pull-up and pull-down resistors.
5. AFR selects the peripheral alternate function.
6. AFRL is used for GPIO pins 0–7.
7. AFRH is used for GPIO pins 8–15.
8. GPIO peripheral clocks must be enabled before register access.
9. SPI1 peripheral configuration is separate from GPIO configuration.
10. GPIO pin mapping and alternate function selection must be verified using the MCU datasheet.

---

# 8. Next Learning Stage

After completing GPIO configuration, continue with:

1. SPI peripheral clock enable.
2. SPI register configuration.
3. CR1 configuration.
4. CFG1 configuration.
5. CFG2 configuration.
6. TSIZE and transfer control.
7. TXDR and RXDR operation.
8. Polling-based SPI transmission.
9. External MOSI-to-MISO loopback testing.

**Initial SPI loopback test:** Transmit `0x55` and verify that the received value is also `0x55`.


# 9. SPI1 GPIO Configuration – Debugger Verification

## 9.1 Objective

After configuring GPIOA for SPI1, we verified the GPIO registers using the debugger.

**Microcontroller:** STM32H7A3A3ZITBQ

**GPIO Port:** GPIOA

**SPI1 Pins:**

| GPIO Pin | SPI1 Signal |
|---|---|
| PA5 | SPI1_SCK |
| PA6 | SPI1_MISO |
| PA7 | SPI1_MOSI |

The debugger was stopped immediately after executing:

```c
SPI_GPIO_Init(SPI_CHANNEL_1);
```

The following register values were observed.

---

## 9.2 MODER – GPIO Port Mode Register

**Register address:** `0x58020000`

**Debugger value:**

```c
0xABEBABFF
```

**Expected masked value:**

```c
GPIOA->MODER & 0x0000FC00U
```

Expected result:

```c
0x0000A800U
```
![alt text](image-6.png)

### Pin verification

| Pin | MODER bits | Value | Configuration |
|---|---|---|---|
| PA5 | 11:10 | 10 | Alternate Function |
| PA6 | 13:12 | 10 | Alternate Function |
| PA7 | 15:14 | 10 | Alternate Function |

**Result:** Full register value was consistent with the expected configuration. Masked result should be confirmed as `0x0000A800`.

---

## 9.3 OTYPER – GPIO Port Output Type Register

**Register address:** `0x58020004`

**Debugger value:**

```c
0x00000000
```

**Expected masked value:**

```c
GPIOA->OTYPER & 0x000000E0U
```

Expected result:

```c
0x00000000U
```
![alt text](image-7.png)

### Pin verification

| Pin | OTYPER bit | Value | Configuration |
|---|---|---|---|
| PA5 | 5 | 0 | Push-pull |
| PA6 | 6 | 0 | Push-pull |
| PA7 | 7 | 0 | Push-pull |

**Result: PASS**

All three pins are configured as push-pull.

---

## 9.4 OSPEEDR – GPIO Port Output Speed Register

**Register address:** `0x58020008`

**Debugger value:**

```c
0x0C3CFC00
```

**Expected masked value:**

```c
GPIOA->OSPEEDR & 0x0000FC00U
```

Expected result:

```c
0x0000FC00U
```

### Pin verification

| Pin | OSPEEDR bits | Value | Configuration |
|---|---|---|---|
| PA5 | 11:10 | 11 | Very High |
| PA6 | 13:12 | 11 | Very High |
| PA7 | 15:14 | 11 | Very High |

**Result:** Full register value is consistent with the expected configuration. Masked result should be confirmed as `0x0000FC00`.

---

## 9.5 PUPDR – GPIO Port Pull-up/Pull-down Register

**Register address:** `0x5802000C`

**Debugger value:**

```c
0x64000000
```

**Expected masked value:**

```c
GPIOA->PUPDR & 0x0000FC00U
```

Expected result:

```c
0x00000000U
```
![alt text](image-8.png)
### Pin verification

| Pin | PUPDR bits | Value | Configuration |
|---|---|---|---|
| PA5 | 11:10 | 00 | No pull-up/pull-down |
| PA6 | 13:12 | 00 | No pull-up/pull-down |
| PA7 | 15:14 | 00 | No pull-up/pull-down |

**Result:** Full register value is consistent with the expected configuration. Masked result should be confirmed as `0x00000000`.

---

## 9.6 AFRL – GPIO Alternate Function Low Register

**Register address:** `0x58020020`

**Debugger value:**

```c
0x55500000
```

**Expected masked value:**

```c
GPIOA->AFR[0] & 0xFFF00000U
```

Expected result:

```c
0x55500000U
```
![alt text](image-5.png)
### Pin verification

| Pin | AFRL bits | Binary | Alternate Function |
|---|---|---|---|
| PA5 | 23:20 | 0101 | AF5 |
| PA6 | 27:24 | 0101 | AF5 |
| PA7 | 31:28 | 0101 | AF5 |

**Result: PASS**

All three pins are configured for AF5.

---

## 9.7 Debugger Verification Summary

| Register | Address | Observed full value | Expected masked value |
|---|---|---|---|
| MODER | 0x58020000 | 0xABEBABFF | 0x0000A800 |
| OTYPER | 0x58020004 | 0x00000000 | 0x00000000 |
| OSPEEDR | 0x58020008 | 0x0C3CFC00 | 0x0000FC00 |
| PUPDR | 0x5802000C | 0x64000000 | 0x00000000 |
| AFRL | 0x58020020 | 0x55500000 | 0x55500000 |

**Note:** MODER, OSPEEDR and PUPDR complete register values are consistent with the intended pin settings, but their masked expressions should still be evaluated to record definitive verification.

---

## 9.8 Conclusion

The GPIOA configuration for SPI1 has been implemented and inspected using the debugger.

The configuration covers:

1. Alternate Function mode for PA5, PA6 and PA7.
2. Push-pull output type.
3. Very-high output speed.
4. No internal pull-up/pull-down.
5. AF5 selection for SPI1.

The observed OTYPER and AFRL values exactly match their expected configurations.

The remaining masked checks for MODER, OSPEEDR and PUPDR should be completed before marking all five registers fully verified.

### Next Stage

Proceed to SPI peripheral register verification:

1. RCC SPI1 clock enable (already implemented).
2. SPI_CR1 configuration.
3. SPI_CFG1 configuration.
4. SPI_CFG2 configuration.
5. SPI_CR2 transfer-size configuration.
6. Polling-based SPI transmission and reception.

**GPIO configuration theory and debugger verification are now documented separately from SPI peripheral configuration.**