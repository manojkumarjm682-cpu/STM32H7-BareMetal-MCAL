# Chapter 1 - Understanding GPIO Registers

# Table of Contents
## Table of Contents

- [1. Introduction](#1-introduction)
- [2. What is a GPIO Register?](#2-what-is-a-gpio-register)
- [3. Why Do We Need GPIO Registers?](#3-why-do-we-need-gpio-registers)
- [4. Where Are GPIO Registers Located?](#4-where-are-gpio-registers-located)
- [5. GPIO Register Set](#5-gpio-register-set)
- [6. MODER Register](#6-moder-register)
  - [6.1 Why Does MODER Exist?](#61-why-does-moder-exist)
  - [6.2 Why 2 Bits Per Pin?](#62-why-2-bits-per-pin)
  - [6.3 MODER Bit Layout](#63-moder-bit-layout)
  - [6.4 GPIO Modes](#64-gpio-modes)
  - [6.5 Why Do We Shift?](#65-why-do-we-shift)
- [7. OTYPER Register](#7-otyper-register)
  - [7.1 Why Does OTYPER Exist?](#71-why-does-otyper-exist)
  - [7.2 OTYPER Bit Layout](#72-otyper-bit-layout)
  - [7.3 Push-Pull Output](#73-push-pull-output)
  - [7.4 Open-Drain Output](#74-open-drain-output)
  - [7.5 Why I²C Uses Open-Drain](#75-why-i²c-uses-open-drain)
- [8. Summary](#8-summary)
- [9. OSPEEDR (GPIO Output Speed Register)](#9-ospeedr-gpio-output-speed-register)
- [10. PUPDR (GPIO Pull-Up/Pull-Down Register)](#10-pupdr-gpio-pull-uppull-down-register)
  - [10.1 Why Do We Need the PUPDR Register?](#101-why-do-we-need-the-pupdr-register)
  - [10.2 What is a Floating Pin?](#102-what-is-a-floating-pin)
  - [10.3 How Do We Know the Pin is Floating?](#103-how-do-we-know-the-pin-is-floating)
  - [10.4 Pull-Up Resistor](#104-pull-up-resistor)
  - [10.5 Pull-Down Resistor](#105-pull-down-resistor)
  - [10.6 Does the Pull-Up Resistor Turn ON and OFF?](#106-does-the-pull-up-resistor-turn-on-and-off)
  - [10.7 PUPDR Bit Layout](#107-pupdr-bit-layout)
  - [10.8 PUPDR Configuration](#108-pupdr-configuration)
  - [10.9 Example](#109-example)
  - [10.10 Key Points](#1010-key-points)
- [11. IDR (GPIO Input Data Register)](#11-idr-gpio-input-data-register)
  - [11.1 Why Does the IDR Register Exist?](#111-why-does-the-idr-register-exist)
  - [11.2 What Does the IDR Register Store?](#112-what-does-the-idr-register-store)
  - [11.3 IDR Bit Layout](#113-idr-bit-layout)
  - [11.4 Reading the IDR Register](#114-reading-the-idr-register)
  - [11.5 Can Software Write to the IDR Register?](#115-can-software-write-to-the-idr-register)
  - [11.6 Example](#116-example)
  - [11.7 Summary](#117-summary)
- [12. ODR (GPIO Output Data Register)](#12-odr-gpio-output-data-register)
  - [12.1 Why Does the ODR Register Exist?](#121-why-does-the-odr-register-exist)
  - [12.2 What Does the ODR Register Store?](#122-what-does-the-odr-register-store)
  - [12.3 ODR Bit Layout](#123-odr-bit-layout)
  - [12.4 Writing to the ODR Register](#124-writing-to-the-odr-register)
  - [12.5 Reading the ODR Register](#125-reading-the-odr-register)
  - [12.6 Example](#126-example)
  - [12.7 Summary](#127-summary)
- [13. BSRR (GPIO Bit Set/Reset Register)](#13-bsrr-gpio-bit-setreset-register)
  - [13.1 Why Does the BSRR Register Exist?](#131-why-does-the-bsrr-register-exist)
  - [13.2 BSRR Bit Layout](#132-bsrr-bit-layout)
  - [13.3 Setting a GPIO Pin](#133-setting-a-gpio-pin)
  - [13.4 Resetting a GPIO Pin](#134-resetting-a-gpio-pin)
  - [13.5 Summary](#135-summary)
- [14. LCKR (GPIO Configuration Lock Register)](#14-lckr-gpio-configuration-lock-register)
  - [14.1 Why Does the LCKR Register Exist?](#141-why-does-the-lckr-register-exist)
  - [14.2 LCKR Bit Layout](#142-lckr-bit-layout)
  - [14.3 Summary](#143-summary)
- [15. AFRL / AFRH (GPIO Alternate Function Registers)](#15-afrl--afrh-gpio-alternate-function-registers)
---

# 1. Introduction

A GPIO driver is one of the first drivers every embedded engineer learns because every peripheral eventually communicates through GPIO pins.

Before we understand how to configure a GPIO pin, we must first understand the registers that control it.

Many beginners simply memorize register names like MODER, OTYPER, PUPDR, and ODR. However, writing a GPIO driver becomes much easier if we first understand why these registers exist.

A GPIO driver is nothing more than software that reads from and writes to GPIO registers.

---

# 2. What is a GPIO Register?

A register is a small hardware memory location inside the GPIO peripheral.

Unlike normal RAM, GPIO registers are directly connected to hardware.

Whenever the CPU writes a value into a GPIO register, the GPIO hardware immediately reacts according to that value.

For example,

- Changing MODER changes the mode of a pin.
- Changing OTYPER changes the output type.
- Changing ODR changes the output voltage.

A register is not simply used to store data.

**Registers control hardware.**

This is one of the most important concepts in embedded systems.

---

# 3. Why Do We Need GPIO Registers?

Suppose we have GPIO pin PA0.

How does the hardware know whether PA0 should:

- Read a push button?
- Blink an LED?
- Work as UART?
- Work as SPI?
- Work as Analog Input?

The hardware cannot guess.

The CPU must tell the GPIO hardware how every pin should behave.

That information is stored inside GPIO registers.

Registers tell the GPIO hardware:

- What the pin should do.
- How the pin should behave.
- How the hardware should control that pin.

Without GPIO registers, the GPIO peripheral would have no idea how to operate each pin.

---

# 4. Where Are GPIO Registers Located?

GPIO registers are located inside every GPIO peripheral.

For example,

```text
GPIOA

MODER
OTYPER
OSPEEDR
PUPDR
IDR
ODR
BSRR
AFR

----------------------------

GPIOB

MODER
OTYPER
OSPEEDR
PUPDR
IDR
ODR
BSRR
AFR
```

Although GPIOA and GPIOB have registers with the same names, they are completely independent peripherals.

Changing GPIOA registers never affects GPIOB registers.

This is because every GPIO peripheral has its own hardware and its own memory addresses.

---

# 5. GPIO Register Set

The important GPIO registers are:

| Register | Purpose |
|-----------|---------|
| MODER | Select GPIO Mode |
| OTYPER | Select Output Type |
| OSPEEDR | Configure Output Speed |
| PUPDR | Configure Pull-Up/Pull-Down |
| IDR | Read Input |
| ODR | Write Output |
| BSRR | Atomic Set/Reset Output |
| AFR | Select Alternate Function |

Every GPIO driver mainly works by configuring these registers.

---

# 6. MODER Register

## 6.1 Why Does MODER Exist?

The first thing the GPIO hardware needs to know is:

**"What should this pin do?"**

For example,

```text
PA0 → LED

PA1 → Push Button

PA2 → UART

PA3 → ADC
```

Without configuration, every GPIO pin is just a physical pin.

The hardware does not know how each pin should behave.

The CPU solves this by writing the required mode into the MODER register.

The GPIO hardware reads MODER and configures each pin accordingly.

MODER only decides the operating mode of a GPIO pin.

It does **not** decide:

- HIGH or LOW
- Push-Pull or Open-Drain
- Pull-Up or Pull-Down

Those are controlled by different registers.

---

## 6.2 Why 2 Bits Per Pin?

Every GPIO pin supports four operating modes.

| Bits | Mode |
|------|------|
| 00 | Input |
| 01 | Output |
| 10 | Alternate Function |
| 11 | Analog |

One bit can represent only two values.

```
0
1
```

Two bits can represent four values.

```
00
01
10
11
```

Therefore STM32 designers allocated two bits for every GPIO pin.

Since one GPIO port contains sixteen pins,

```
16 Pins × 2 Bits = 32 Bits
```

Therefore MODER is a 32-bit register.

This is not random.

It is a hardware design decision.

---

## 6.3 MODER Bit Layout

```
Pin0  → Bits [1:0]

Pin1  → Bits [3:2]

Pin2  → Bits [5:4]

Pin3  → Bits [7:6]

Pin4  → Bits [9:8]

Pin5  → Bits [11:10]

...

Pin15 → Bits [31:30]
```

Every GPIO pin occupies two consecutive bits.

---

## 6.4 GPIO Modes

The MODER register supports four operating modes.

### Input Mode (00)

The GPIO pin only reads the voltage present on the pin.

It does not drive HIGH or LOW.

Example:

- Push Button
- Switch
- Sensor Output

---

### Output Mode (01)

The GPIO pin actively drives HIGH or LOW.

Example:

- LED
- Relay
- Buzzer

---

### Alternate Function Mode (10)

The GPIO pin is controlled by another peripheral.

Example:

- UART
- SPI
- I²C
- CAN
- Timer PWM

---

### Analog Mode (11)

The GPIO pin is connected to analog peripherals.

Example:

- ADC
- DAC

---

## 6.5 Why Do We Shift?

Suppose we want to configure Pin 5.

Pin 5 uses bits:

```
[11:10]
```

Output Mode is

```
01
```

Those two bits cannot remain at bit position 0.

They must be moved to bits [11:10].

Therefore we shift.

Example:

```c
mode << (2 * PinNumber)
```

If

```
Pin = 5

Mode = 01
```

Then

```c
01 << (2 * 5)

↓

01 << 10
```

Now the value is positioned correctly for Pin 5.

This is why every GPIO driver uses

```c
2 * PinNumber
```

inside MODER configuration.

---

# 7. OTYPER Register

## 7.1 Why Does OTYPER Exist?

Once MODER configures a pin as Output,

the GPIO hardware still needs to know

**"How should I drive this output?"**

OTYPER answers this question.

There are only two choices.

- Push-Pull
- Open-Drain

---

## 7.2 OTYPER Bit Layout

Unlike MODER,

every GPIO pin requires only one bit.

```
Bit0 → Pin0

Bit1 → Pin1

Bit2 → Pin2

...

Bit15 → Pin15
```

| Bit | Output Type |
|-----|--------------|
| 0 | Push-Pull |
| 1 | Open-Drain |

---

## 7.3 Push-Pull Output

Push-Pull uses two internal MOSFETs.

```
       VDD (3.3V)
          │
      P-MOSFET
          │
       GPIO Pin
          │
      N-MOSFET
          │
         GND
```

The GPIO hardware can actively connect the GPIO pin either to **VDD** or to **GND**.

### When the Output is HIGH (Logic 1)

The GPIO turns **ON** the **P-MOSFET** and turns **OFF** the **N-MOSFET**.

```
VDD (3.3V)
    │
 P-MOSFET (ON)
    │
 GPIO Pin
    │
 N-MOSFET (OFF)
    │
   GND
```

The GPIO pin is directly connected to **VDD (3.3V)**.

As a result:

- The pin voltage becomes approximately **3.3V**.
- The GPIO **sources current** to the external circuit.
- Devices such as LEDs or other digital circuits can receive current from the GPIO pin.

---

### When the Output is LOW (Logic 0)

The GPIO turns **OFF** the **P-MOSFET** and turns **ON** the **N-MOSFET**.

```
VDD (3.3V)
    │
 P-MOSFET (OFF)
    │
 GPIO Pin
    │
 N-MOSFET (ON)
    │
   GND
```

The GPIO pin is directly connected to **Ground (0V)**.

As a result:

- The pin voltage becomes approximately **0V**.
- The GPIO **sinks current** from the external circuit to ground.

---

Since the GPIO can actively drive the pin to **both VDD (HIGH)** and **GND (LOW)**, this configuration is called **Push-Pull**.

Push-Pull is the default output type in STM32 and is commonly used for driving LEDs, relays, buzzers, and other digital output devices.


## 7.4 Open-Drain Output

Open-Drain disables the P-MOSFET.

Only the N-MOSFET remains.

```
GPIO Pin
    │
N-MOSFET
    │
   GND
```

If the transistor turns ON,

the pin becomes LOW.

If the transistor turns OFF,

the GPIO pin is disconnected from both VDD and GND.

The pin enters High-Impedance (Hi-Z).

The GPIO cannot generate HIGH by itself.

Therefore an external Pull-Up resistor is normally required.

---

## 7.5 Why I²C Uses Open-Drain
# Understanding Open-Drain Output (In Depth)

## Introduction

One of the most confusing concepts in GPIO is **Open-Drain**.

Many beginners memorize:

> "I²C uses Open-Drain."

without understanding **why**.

Instead of memorizing it, let's understand how the hardware actually works.

---

# Step 1 : Start with Push-Pull

Inside every GPIO output pin, there are two MOSFETs.

```
           VDD (3.3V)
               │
          P-MOSFET
               │
            GPIO Pin
               │
          N-MOSFET
               │
              GND
```

The GPIO controls these two MOSFETs.

---

## When Output = HIGH

The GPIO turns

- P-MOSFET → ON
- N-MOSFET → OFF

```
           VDD
            │
      P-MOSFET (ON)
            │
         GPIO Pin
            │
      N-MOSFET (OFF)
            │
           GND
```

The GPIO pin becomes directly connected to **VDD**.

Result

- Pin Voltage ≈ 3.3V
- GPIO sources current to the external circuit.

---

## When Output = LOW

The GPIO turns

- P-MOSFET → OFF
- N-MOSFET → ON

```
           VDD
            │
      P-MOSFET (OFF)
            │
         GPIO Pin
            │
      N-MOSFET (ON)
            │
           GND
```

The GPIO pin becomes directly connected to **Ground**.

Result

- Pin Voltage ≈ 0V
- GPIO sinks current from the external circuit.

---

Since GPIO can actively drive

- HIGH
- LOW

this configuration is called **Push-Pull**.

---

# Step 2 : What is Open-Drain?

Now imagine we remove the P-MOSFET.

```
        GPIO Pin
            │
      N-MOSFET
            │
           GND
```

Now the GPIO only has one transistor.

Immediately ask yourself...

> Can the GPIO still connect the pin to VDD?

The answer is

**No.**

There is no hardware connection to VDD anymore.

The GPIO can only connect the pin to Ground.

---

# Step 3 : What happens when the transistor is ON?

```
GPIO Pin
    │
N-MOSFET (ON)
    │
   GND
```

The GPIO pin is directly connected to Ground.

Result

```
Pin Voltage = 0V
```

The GPIO can successfully generate LOW.

---

# Step 4 : What happens when the transistor is OFF?

```
GPIO Pin

N-MOSFET (OFF)

GND
```

Now look carefully.

The GPIO pin is

- not connected to VDD
- not connected to GND

So where is it connected?

The answer is

**Nowhere.**

This state is called

- High Impedance (Hi-Z)
- Floating

The GPIO is not driving the pin anymore.

---

# Step 5 : So how does the pin become HIGH?

Excellent question.

The GPIO cannot make it HIGH.

Someone else must do it.

That "someone" is a **Pull-Up Resistor**.

---

# Step 6 : Adding the Pull-Up Resistor

```
          3.3V
            │
      Pull-Up Resistor
            │
            ●──────── GPIO Pin
                     │
                N-MOSFET
                     │
                    GND
```

The pull-up resistor has

- One end connected to VDD
- One end connected to the GPIO pin

Notice that the resistor is **always connected**.

It is never switched ON or OFF.

---

# Step 7 : N-MOSFET OFF

```
          3.3V
            │
      Pull-Up Resistor
            │
            ●──────── GPIO Pin
                     │
              N-MOSFET (OFF)
                     │
                    GND
```

Ask yourself

Is there any path to Ground?

No.

Therefore

Current = 0A

Using Ohm's Law

```
V = I × R

V = 0 × R

V = 0V
```

This means

there is **no voltage drop across the resistor**.

So

Top of resistor = 3.3V

Bottom of resistor = 3.3V

Therefore

```
GPIO Pin = 3.3V
```

Notice something very important.

The GPIO did **not** generate 3.3V.

The resistor simply pulled the pin up to VDD.

This is why it is called a

**Pull-Up Resistor.**

---

# Step 8 : N-MOSFET ON

```
          3.3V
            │
      Pull-Up Resistor
            │
            ●──────── GPIO Pin
                     │
              N-MOSFET (ON)
                     │
                    GND
```

Now there is a complete path.

Current flows.

```
3.3V

↓

Pull-Up Resistor

↓

GPIO Pin

↓

N-MOSFET

↓

Ground
```

Since the transistor directly connects the pin to Ground,

```
GPIO Pin = 0V
```

The resistor limits the current and protects the circuit.

---

# Step 9 : Is the Pull-Up Resistor Enabled Only When the Transistor is OFF?

No.

This is a very common misunderstanding.

The pull-up resistor is

**always physically connected**.

It never turns ON or OFF.

Only the N-MOSFET changes its state.

### N-MOSFET OFF

- No current flows.
- Resistor pulls the pin to 3.3V.
- GPIO Pin = HIGH.

### N-MOSFET ON

- Current flows through the resistor.
- GPIO pin is connected to Ground.
- GPIO Pin = LOW.

The resistor remains connected in both cases.

---

# Step 10 : Why Can't Open-Drain Generate HIGH?

Because the P-MOSFET has been removed.

The GPIO hardware only contains

```
GPIO Pin

↓

Ground
```

There is no path connecting the GPIO pin to VDD.

Therefore

The GPIO can

- Pull LOW ✔

The GPIO cannot

- Drive HIGH ✘

---

# Step 11 : Why Do We Need Open-Drain?

Suppose two STM32 microcontrollers share one communication line.

Using Push-Pull

```
MCU-A ---------------- Wire ---------------- MCU-B
```

Suppose

MCU-A writes

```
HIGH (3.3V)
```

At exactly the same time

MCU-B writes

```
LOW (0V)
```

Now think.

The same wire cannot be

```
3.3V

and

0V
```

at the same time.

Both GPIOs start fighting each other.

One tries to connect the wire to VDD.

The other tries to connect the wire to Ground.

Large current flows directly from VDD to Ground.

This condition is called

**Bus Contention.**

---

# Step 12 : Open-Drain Solves This Problem

Now both GPIOs use Open-Drain.

Each GPIO can only

- Pull LOW
- Release the line

Nobody can force the line HIGH.

Instead,

one pull-up resistor keeps the line HIGH whenever nobody is pulling it LOW.

```
              3.3V
                │
          Pull-Up Resistor
                │
      -------------------------
      │                       │
    MCU-A                  MCU-B
      │                       │
   N-MOSFET               N-MOSFET
      │                       │
     GND                     GND
```

If every transistor is OFF

```
Line = HIGH
```

If even one transistor turns ON

```
Line = LOW
```

Even if

- 2 devices
- 5 devices
- 20 devices

pull the line LOW simultaneously,

there is **no conflict** because everyone is connecting the line to Ground.

No device ever forces the line HIGH.

---

# Golden Rule

Do not memorize

> I²C uses Open-Drain.

Instead remember

> Open-Drain is used whenever multiple devices share the same communication line. Every device is allowed to pull the line LOW, but no device is allowed to force it HIGH. A pull-up resistor is responsible for making the line HIGH whenever no device is pulling it LOW.

Once you understand this concept, the reason why I²C uses Open-Drain becomes obvious.
---

# 8. Summary

In this chapter we learned:

- What a GPIO register is.
- Why GPIO registers exist.
- Where GPIO registers are located.
- Why every GPIO peripheral has its own registers.
- Why MODER exists.
- Why MODER uses two bits per pin.
- Why MODER is a 32-bit register.
- How bit positions are calculated.
- Why shifting is required.
- Why OTYPER exists.
- Push-Pull output.
- Open-Drain output.
- Why Open-Drain is required for I²C communication.

The next chapter covers the **OSPEEDR (Output Speed Register)**.

# 9. OSPEEDR (GPIO Output Speed Register)

## Why Does OSPEEDR Exist?

After configuring a GPIO pin as an output, another question still remains.

> **How fast should the GPIO drive the output?**

This is the purpose of the **OSPEEDR (Output Speed Register)**.

Many beginners think this register controls the GPIO frequency.

**It does not.**

Instead, it controls **how quickly the GPIO output voltage changes from LOW to HIGH and from HIGH to LOW.**

---

# What Does "Output Speed" Mean?

Suppose PA5 is configured as an output.

Your program executes

```c
GPIOA->ODR |= (1 << 5);
```

Immediately the GPIO wants to change the pin from

```
0V

↓

3.3V
```

Many people imagine the voltage changes instantly.

```
3.3V      │
           │
           │
0V ────────┘
```

In reality, this never happens.

The voltage always takes a small amount of time to rise.

---

# Low Output Speed

If Low Speed is selected,

the voltage rises slowly.

```
Voltage

3.3V            /
               /
              /
             /
0V __________/
```

The transition is smooth.

---

# Very High Output Speed

If Very High Speed is selected,

the voltage rises much faster.

```
Voltage

3.3V          │
              │
              │
              │
0V ___________│
```

The transition is much steeper.

---

# What Does OSPEEDR Actually Control?

OSPEEDR controls

- Rise Time (LOW → HIGH)
- Fall Time (HIGH → LOW)

It **does not** control

- CPU Speed
- GPIO Clock
- GPIO Toggle Frequency

Those are controlled by software or other peripherals.

---

# Why Do We Need Different Speeds?

Different applications require different signal characteristics.

For example,

An LED does not care whether the signal rises in

- 5 ns
- 20 ns
- 50 ns

The human eye cannot notice the difference.

So using Very High Speed for an LED is unnecessary.

---

On the other hand,

communication peripherals like

- SPI
- High-Speed Clocks
- Fast Digital Interfaces

require much faster signal transitions.

In such cases,

Very High Speed is useful.

---

# Advantages of Low Speed

- Lower power consumption
- Less electromagnetic interference (EMI)
- Cleaner signals
- Better for LEDs, switches and general GPIO outputs

---

# Advantages of High Speed

- Faster signal transitions
- Suitable for high-speed communication
- Better for SPI and other fast digital interfaces

---

# OSPEEDR Bit Layout

Like the MODER register,

OSPEEDR uses **2 bits per GPIO pin**.

```
Pin0  → Bits [1:0]

Pin1  → Bits [3:2]

Pin2  → Bits [5:4]

Pin3  → Bits [7:6]

...

Pin15 → Bits [31:30]
```

The bit position is calculated using

```c
2 * PinNumber
```

exactly like MODER.

---

# Output Speed Modes

| Bits | Speed |
|------|--------|
| 00 | Low Speed |
| 01 | Medium Speed |
| 10 | High Speed |
| 11 | Very High Speed |

---

# Example

Suppose we want

- PA5
- Very High Speed

Very High Speed

```
11
```

Pin Number

```
5
```

Pin 5 occupies

```
Bits [11:10]
```

Therefore,

the GPIO driver shifts the value into the correct position.

```c
temp = (GPIO_SPEED_FAST << (2 * GPIO_PIN_5));
```

The hardware now knows that Pin 5 should use a faster output transition.

---

# Important Note

A common misunderstanding is:

> "Very High Speed makes the GPIO toggle faster."

This is incorrect.

If your software toggles the GPIO every 1 second,

it will still toggle every 1 second.

The only difference is that the voltage reaches

- 3.3V faster
- 0V faster

The timing of the software does not change.

---

# Summary

- OSPEEDR controls the output transition speed.
- It changes how quickly the pin moves between LOW and HIGH.
- It does not control GPIO frequency.
- Each GPIO pin uses 2 bits.
- Low Speed is suitable for normal GPIO applications.
- High and Very High Speed are mainly used for fast communication interfaces.

# PUPDR (GPIO Pull-Up/Pull-Down Register)

## Why Do We Need the PUPDR Register?

Before understanding the **PUPDR (Pull-Up/Pull-Down Register)**, we must first understand why pull-up and pull-down resistors are required.

---

# Step 1 : Consider an Input Pin

Suppose PA0 is configured as an Input.

```
        STM32

         PA0
          │
```

Nothing is connected to the pin.

Now suppose we continuously read the pin.

```c
GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_0);
```

What should be the value?

```
0 ?

or

1 ?
```

The answer is

**We don't know.**

---

# Why Don't We Know?

Look at the circuit.

```
        STM32

         PA0
          │
```

There is no wire connecting PA0 to

- VDD
- GND

So the pin is connected to neither.

Since no voltage is being applied,

the input voltage is undefined.

This condition is called a **Floating Input**.

---

# How Do We Know It Is Not Connected?

We know simply by looking at the circuit.

Ask yourself two questions.

### Is PA0 connected to VDD?

```
        VDD

(No Wire)

PA0
```

**No.**

---

### Is PA0 connected to GND?

```
PA0

(No Wire)

GND
```

**Again, No.**

Therefore, the GPIO pin is connected to neither VDD nor GND.

---

# What Happens Inside the GPIO?

Suppose the GPIO is configured as Push-Pull.

```
          VDD
           │
      P-MOSFET
           │
        GPIO Pin
           │
      N-MOSFET
           │
          GND
```

The GPIO controls these two MOSFETs.

---

## Output HIGH

```
P-MOSFET = ON

N-MOSFET = OFF
```

```
GPIO Pin

↓

VDD
```

The GPIO pin is directly connected to VDD.

Therefore,

```
GPIO Pin ≈ 3.3V
```

---

## Output LOW

```
P-MOSFET = OFF

N-MOSFET = ON
```

```
GPIO Pin

↓

GND
```

The GPIO pin is directly connected to Ground.

Therefore,

```
GPIO Pin ≈ 0V
```

---

## Open-Drain (Transistor OFF)

Suppose the GPIO is configured as Open-Drain.

```
GPIO Pin
    │
N-MOSFET (OFF)
    │
   GND
```

The transistor behaves like an open switch.

```
GPIO Pin

(No Connection)

GND
```

Since Open-Drain does not have a P-MOSFET,

there is also no connection to VDD.

Therefore,

the GPIO pin is connected to

- Not VDD
- Not GND

The pin is floating.

This state is called **High Impedance (Hi-Z).**

---

# How Do We Fix a Floating Pin?

We give the GPIO pin a default voltage.

There are two methods.

---

# Method 1 : Pull-Up Resistor

```
         3.3V
           │
     Pull-Up Resistor
           │
         GPIO Pin
```

One end of the resistor is connected to

**VDD**

The other end is connected to

**GPIO Pin**

If nothing else drives the pin,

the resistor pulls the GPIO pin to

```
3.3V
```

Therefore,

```
Default Logic Level = HIGH
```

---

# Method 2 : Pull-Down Resistor

```
GPIO Pin
    │
Pull-Down Resistor
    │
   GND
```

One end of the resistor is connected to

**GPIO Pin**

The other end is connected to

**Ground**

If nothing else drives the pin,

the resistor pulls the GPIO pin to

```
0V
```

Therefore,

```
Default Logic Level = LOW
```

---

# Does the Pull-Up Resistor Turn ON and OFF?

**No.**

The pull-up resistor is always physically connected.

Only the transistor changes its state.

---

## N-MOSFET OFF

```
         3.3V
           │
     Pull-Up Resistor
           │
         GPIO Pin
           │
     N-MOSFET (OFF)
           │
          GND
```

There is no path to Ground.

Current does not flow.

Therefore,

there is no voltage drop across the resistor.

So,

```
GPIO Pin = 3.3V
```

The resistor pulls the pin HIGH.

---

## N-MOSFET ON

```
         3.3V
           │
     Pull-Up Resistor
           │
         GPIO Pin
           │
     N-MOSFET (ON)
           │
          GND
```

Now there is a complete path.

Current flows.

```
3.3V

↓

Pull-Up Resistor

↓

GPIO Pin

↓

N-MOSFET

↓

Ground
```

The GPIO pin becomes

```
0V
```

The pull-up resistor is still connected.

It never turns OFF.

The transistor simply provides a stronger path to Ground.

---

# The PUPDR Register

Now that we understand pull-up and pull-down resistors, let's see how STM32 provides them internally.

Instead of connecting external resistors for every GPIO input pin, STM32 contains weak internal pull-up and pull-down resistors.

The **PUPDR (GPIO Pull-Up/Pull-Down Register)** allows us to enable them.

---

# Why Does the PUPDR Register Exist?

The PUPDR register is used to prevent GPIO input pins from floating.

It allows us to configure the default logic level of a GPIO input pin.

The available configurations are:

- No Pull
- Pull-Up
- Pull-Down

---

# PUPDR Bit Layout

Like the MODER and OSPEEDR registers, the PUPDR register uses **2 bits for each GPIO pin**.

```
Pin0  → Bits [1:0]

Pin1  → Bits [3:2]

Pin2  → Bits [5:4]

...

Pin15 → Bits [31:30]
```

The bit position is calculated using

```c
2 * PinNumber
```

---

# PUPDR Configuration

| Bits | Configuration |
|------|---------------|
| 00 | No Pull-Up / No Pull-Down |
| 01 | Pull-Up |
| 10 | Pull-Down |
| 11 | Reserved |

---

# Example

S# 8.X Why Do We Need Pull-Up and Pull-Down Resistors?

When a GPIO pin is configured as an **Input**, the GPIO peripheral only **reads** the voltage present on the pin.

It does **not** generate any voltage.

```
External Circuit

      │

      ▼

GPIO Pin

      │

GPIO Input Buffer

      │

CPU
```

This raises an important question.

> **If the GPIO only reads the voltage, who provides the actual HIGH or LOW signal?**

The answer is:

**The external circuit.**

For example,

- A push button
- A sensor
- Another microcontroller
- A communication peripheral

These external devices drive the GPIO pin either HIGH or LOW, and the GPIO simply reads that voltage.

---

## What Happens If Nothing Is Connected?

Now imagine an input pin with nothing connected to it.

```
GPIO Input

    │

   PA5

    │

(No External Circuit)
```

Since no device is driving the pin,

the voltage on the pin becomes undefined.

The pin may randomly read

```
0

1

0

1

...
```

because of

- Electrical noise
- Leakage currents
- Electromagnetic interference (EMI)

This condition is called a **Floating Input**.

A floating input is unreliable because the CPU may read random values even though no external device is connected.

---

## How Does a Pull-Up Resistor Solve This?

To prevent a floating input,

STM32 provides an internal Pull-Up resistor.

```
      VDD (3.3V)

          │

    Pull-Up Resistor

          │

         PA5

          │

    GPIO Input Buffer
```

When no external device is connected,

the Pull-Up resistor gently pulls the pin towards **VDD (Logic 1).**

Therefore,

the default value becomes

```
Logic 1
```

---

## What Happens When an External Device Drives the Pin?

Suppose a push button connects PA5 directly to Ground.

```
      VDD

       │

 Pull-Up Resistor

       │

      PA5

       │

    Push Button

       │

      GND
```

When the button is **not pressed**,

the Pull-Up resistor keeps the pin at

```
Logic 1
```

When the button is **pressed**,

the pin is directly connected to Ground.

Ground is a much stronger connection than the weak Pull-Up resistor.

Therefore,

the pin becomes

```
Logic 0
```

The GPIO now reads the actual value coming from the external circuit.

The Pull-Up resistor does **not** prevent the external circuit from changing the pin state.

It only provides a **default value** when nobody is driving the pin.

---

## Pull-Down Resistor

A Pull-Down resistor works exactly the opposite way.

```
      PA5

       │

 Pull-Down Resistor

       │

      GND
```

When nothing is connected,

the resistor pulls the pin towards Ground.

Therefore,

the default value becomes

```
Logic 0
```

If an external device drives the pin to **3.3V**,

the GPIO reads

```
Logic 1
```

Again,

the external circuit overrides the weak Pull-Down resistor.

---

## Summary

- GPIO Input mode only reads the voltage on the pin.
- The external circuit provides the actual HIGH or LOW signal.
- If no external circuit drives the pin, the input becomes floating.
- A floating input can randomly read HIGH or LOW because of electrical noise.
- The Pull-Up resistor gives the pin a default value of **Logic 1**.
- The Pull-Down resistor gives the pin a default value of **Logic 0**.
- When an external device drives the pin, it overrides the weak internal Pull-Up or Pull-Down resistor.

---

# Example

Suppose we want to enable the Pull-Up resistor for **PA5**.

Pin 5 occupies

```
Bits [11:10]
```

The Pull-Up configuration is

```
01
```

Therefore,

the driver shifts the value into the correct position.

```c
temp = (GPIO_PULLUP << (2 * GPIO_PIN_5));
```

The GPIO hardware now enables the internal Pull-Up resistor for PA5.

---

# Key Points

- PUPDR stands for **GPIO Pull-Up/Pull-Down Register**.
- It prevents GPIO input pins from floating.
- STM32 provides weak internal Pull-Up and Pull-Down resistors.
- Each GPIO pin uses 2 bits.
- 00 → No Pull
- 01 → Pull-Up
- 10 → Pull-Down
- 11 → Reserved
- PUPDR is mainly used with Input mode to provide a stable default logic level.

# 11. IDR (GPIO Input Data Register)

## 11.1 Why Does the IDR Register Exist?

After configuring a GPIO pin as an **Input**, the CPU needs a way to know the current logic level of the pin.

For example, if a push button is connected to PA0, the CPU must know whether the button is pressed or released.

The GPIO hardware continuously monitors the voltage on every GPIO pin and stores the result in the **IDR (Input Data Register)**.

The CPU simply reads this register.

---

## 11.2 What Does the IDR Register Store?

The IDR register stores the current logic level of every GPIO pin.

- Logic HIGH (≈3.3V) → Bit becomes **1**
- Logic LOW (≈0V) → Bit becomes **0**

Example

```

PA0 = HIGH
PA1 = LOW
PA2 = HIGH
PA3 = HIGH

```

IDR becomes

```

Bit3 Bit2 Bit1 Bit0

1    1    0    1

```

---

## 11.3 IDR Bit Layout

Each GPIO pin uses one bit.

```

Bit0 → Pin0

Bit1 → Pin1

Bit2 → Pin2

...

Bit15 → Pin15

```

Only the lower 16 bits are used.

---

## 11.4 Reading the IDR Register

Read the complete register

```c
uint32_t value = GPIOA->IDR;
```

Read only PA5

```c
uint8_t state = (GPIOA->IDR >> 5) & 0x01;
```

If

```
state == 1
```

PA5 is HIGH.

If

```
state == 0
```

PA5 is LOW.

---

## 11.5 Can Software Write to the IDR Register?

No.

The IDR register is **Read-Only (RO).**

Software cannot change its value.

Only the GPIO hardware updates the register whenever the voltage on the GPIO pin changes.

---

## 11.6 Example

Suppose

```

PA0 = HIGH
PA1 = LOW
PA2 = LOW
PA3 = HIGH

```

IDR contains

```

0000000000001001

```

---

## 11.7 Summary

- IDR stands for Input Data Register.
- Stores the current logic level of every GPIO pin.
- One bit per GPIO pin.
- Read-Only register.
- Updated automatically by GPIO hardware.
- Used to read switches, sensors and other digital inputs.

---

# 12. ODR (GPIO Output Data Register)

## 12.1 Why Does the ODR Register Exist?

The IDR register allows the CPU to read a GPIO pin.

But how does the CPU make a GPIO output HIGH or LOW?

The answer is the **ODR (Output Data Register).**

The CPU writes to the ODR register, and the GPIO hardware drives the output pin accordingly.

---

## 12.2 What Does the ODR Register Store?

The ODR register stores the output value that should appear on each GPIO pin.

If a bit is

```

1

```

the GPIO drives the corresponding pin HIGH.

If a bit is

```

0

```

the GPIO drives the corresponding pin LOW.

Example

```

Bit3 Bit2 Bit1 Bit0

1    0    1    0

```

Results in

```

PA3 = HIGH

PA2 = LOW

PA1 = HIGH

PA0 = LOW

```

---

## 12.3 ODR Bit Layout

Each GPIO pin uses one bit.

```

Bit0 → Pin0

Bit1 → Pin1

Bit2 → Pin2

...

Bit15 → Pin15

```

---

## 12.4 Writing to the ODR Register

Set PA5 HIGH

```c
GPIOA->ODR |= (1 << 5);
```

Set PA5 LOW

```c
GPIOA->ODR &= ~(1 << 5);
```

Toggle PA5

```c
GPIOA->ODR ^= (1 << 5);
```

---

## 12.5 Reading the ODR Register

Although ODR is mainly used for writing,

it can also be read.

```c
uint32_t value = GPIOA->ODR;
```

This tells the CPU what output value has been written to the GPIO.

---

## 12.6 Example

Suppose

```

GPIOA->ODR = 0x0009;

```

Binary

```

0000000000001001

```

Therefore

| GPIO Pin | Output |
|----------|--------|
| PA0 | HIGH |
| PA1 | LOW |
| PA2 | LOW |
| PA3 | HIGH |

---

## 12.7 Summary

- ODR stands for Output Data Register.
- Stores the output value of every GPIO pin.
- One bit per GPIO pin.
- Read and Write register.
- Writing 1 drives the pin HIGH.
- Writing 0 drives the pin LOW.
- Commonly used to control LEDs, relays and other output devices.

---

# Important Note

Although ODR works correctly, professional STM32 drivers usually **do not use ODR to set or clear GPIO pins during normal operation**.

Instead, they use the **BSRR (Bit Set/Reset Register)** because it performs **atomic operations** and avoids **Read-Modify-Write problems**.

The **BSRR register** is one of the most important GPIO registers, and we'll study it in depth next.

# 13. BSRR (GPIO Bit Set/Reset Register)

## 13.1 Why Does the BSRR Register Exist?

The ODR register can be used to make a GPIO pin HIGH or LOW.

However, changing only one bit in ODR usually requires a **Read-Modify-Write** operation.

To avoid this, STM32 provides the **BSRR (Bit Set/Reset Register)**.

The BSRR register allows the CPU to set or reset a GPIO pin in **one write operation**.

This operation is called **Atomic**, meaning it cannot be interrupted in the middle.

---

## 13.2 BSRR Bit Layout

```
Bits [15:0]   → Set GPIO Pins

Bits [31:16]  → Reset GPIO Pins
```

Each GPIO pin uses one bit.

---

## 13.3 Setting a GPIO Pin

To make PA5 HIGH

```c
GPIOA->BSRR = (1 << 5);
```

Bit 5 is written.

The GPIO hardware automatically sets PA5 HIGH.

---

## 13.4 Resetting a GPIO Pin

To make PA5 LOW

```c
GPIOA->BSRR = (1 << (5 + 16));
```

Bit 21 is written.

The GPIO hardware automatically resets PA5 LOW.

---

## 13.5 Summary

- BSRR stands for Bit Set/Reset Register.
- Used instead of ODR for fast and atomic GPIO updates.
- Lower 16 bits set GPIO pins.
- Upper 16 bits reset GPIO pins.
- Preferred in professional GPIO drivers.

---

# 14. LCKR (GPIO Configuration Lock Register)

## 14.1 Why Does the LCKR Register Exist?

Sometimes a GPIO configuration should never change after initialization.

The **LCKR (Lock Register)** allows the GPIO configuration to be locked.

After locking, registers such as

- MODER
- OTYPER
- OSPEEDR
- PUPDR
- AFR

cannot be modified until the next system reset.

---

## 14.2 LCKR Bit Layout

Each GPIO pin has one lock bit.

```
Bit0  → Pin0

Bit1  → Pin1

...

Bit15 → Pin15

Bit16 → Lock Key
```

Locking requires a special hardware sequence.

Normally, most applications never use this register.

---

## 14.3 Summary

- LCKR stands for Lock Register.
- Prevents accidental modification of GPIO configuration.
- Mostly used in safety-critical applications.
- Rarely used in normal embedded projects.