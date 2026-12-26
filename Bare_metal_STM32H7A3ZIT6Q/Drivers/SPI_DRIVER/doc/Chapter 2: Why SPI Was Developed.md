# Chapter 2: Why SPI Was Developed

## Table of Contents

1. [Introduction](#1-introduction)
2. [Evolution of Communication](#2-evolution-of-communication)
3. [Problems with Parallel Communication](#3-problems-with-parallel-communication)
4. [Why UART Was Not Enough](#4-why-uart-was-not-enough)
5. [Why I²C Was Not Enough](#5-why-i²c-was-not-enough)
6. [The Birth of SPI](#6-the-birth-of-spi)
7. [Design Goals of SPI](#7-design-goals-of-spi)
8. [Where SPI is Used](#8-where-spi-is-used)
9. [Summary](#9-summary)
10. [Key Takeaways](#10-key-takeaways)

---

# 1. Introduction

As embedded systems became more advanced, microcontrollers needed to communicate with an increasing number of external devices such as:

- Sensors
- EEPROM
- Flash Memory
- ADCs
- DACs
- LCD Displays
- Touch Controllers
- Other Microcontrollers

Initially, engineers used existing communication methods like Parallel Communication and UART. However, these methods had several limitations.

To overcome these limitations, new communication protocols were developed.

One of the most successful protocols is **SPI (Serial Peripheral Interface)**.

Before understanding how SPI works, we must first understand **why it was invented**.

---

# 2. Evolution of Communication

Communication methods evolved as embedded systems became more complex.

```text
Parallel Communication
        │
        ▼
Asynchronous Communication (UART)
        │
        ▼
Synchronous Communication
     ├── SPI
     ├── I²C
     └── I3C
```

Each new protocol was created to solve specific problems that older protocols could not handle efficiently.

---

# 3. Problems with Parallel Communication

Parallel communication transfers multiple bits simultaneously.

Example:

```text
8-bit Data

MCU                    Peripheral

D7 --------------------- D7
D6 --------------------- D6
D5 --------------------- D5
D4 --------------------- D4
D3 --------------------- D3
D2 --------------------- D2
D1 --------------------- D1
D0 --------------------- D0
```

Although this approach is fast, it introduces several problems.

---

## Problem 1: Too Many Wires

An 8-bit interface requires at least:

- 8 Data Lines
- Clock Line
- Control Signals
- Ground

As data width increases, the number of required wires also increases.

This makes PCB routing difficult.

---

## Problem 2: High PCB Cost

More wires require:

- Larger PCB area
- More connector pins
- More routing layers

This increases manufacturing cost.

---

## Problem 3: Signal Skew

Signals do not always arrive at the same time.

```text
Ideal

D0 ███████
D1 ███████
D2 ███████

Actual

D0 ███████
D1   ███████
D2     ███████
```

This timing difference is called **Signal Skew**.

At high speeds, signal skew can cause incorrect data reception.

---

## Problem 4: Higher EMI

Multiple high-speed data lines switching simultaneously generate more electromagnetic interference (EMI).

This becomes a serious issue in automotive and industrial systems.

---

## Conclusion

Parallel communication is excellent for very high bandwidth over short distances, but it is expensive and difficult to scale.

---

# 4. Why UART Was Not Enough

UART solved many problems of parallel communication.

It reduced wiring significantly.

```text
MCU -------- TX -------- Device
MCU -------- RX -------- Device
```

However, UART introduced new limitations.

---

## Limitation 1: No Shared Clock

UART is asynchronous.

Both devices must independently generate the same baud rate.

Even small clock mismatches can cause communication errors over long transfers.

---

## Limitation 2: Lower Speed

UART speed is limited by baud rate accuracy and framing overhead.

Typical baud rates include:

- 9600
- 115200
- 1 Mbps (some devices)

Many peripherals require much higher communication speeds.

---

## Limitation 3: Point-to-Point Communication

UART generally connects:

One Transmitter ↔ One Receiver

Connecting multiple peripherals becomes more complicated.

---

## Limitation 4: Communication Overhead

Each UART frame includes:

- Start Bit
- Data Bits
- Optional Parity Bit
- Stop Bit(s)

Example:

```text
Start  Data(8)  Stop

 0   10101100   1
```

Not every transmitted bit carries useful data.

This reduces communication efficiency.

---

## Conclusion

UART is excellent for:

- Debugging
- GPS
- Bluetooth
- Serial terminals

However, it is not ideal for high-speed peripheral communication.

---

# 5. Why I²C Was Not Enough

I²C was developed to allow multiple devices to communicate using only two wires.

```text
SCL
SDA
```

This significantly reduced wiring.

However, I²C also has limitations.

---

## Limitation 1: Lower Speed

Traditional I²C speeds are:

- 100 kHz
- 400 kHz
- 1 MHz
- 3.4 MHz (High-Speed Mode)

Many peripherals require much higher throughput.

---

## Limitation 2: Pull-up Resistors

I²C uses open-drain outputs.

Both SCL and SDA require pull-up resistors.

Large bus capacitance slows signal transitions, limiting speed.

---

## Limitation 3: Half-Duplex Communication

Data can travel in only one direction at a time.

Simultaneous transmit and receive are not possible.

---

## Limitation 4: Protocol Overhead

Every transfer includes:

- Start Condition
- Address
- Acknowledge (ACK/NACK)
- Data
- Stop Condition

This increases protocol overhead compared to SPI.

---

## Conclusion

I²C is excellent for:

- Configuration registers
- Low-speed sensors
- RTCs
- EEPROMs

It is not the best choice for high-speed continuous data transfers.

---

# 6. The Birth of SPI

Engineers needed a protocol that was:

- Faster than UART
- Simpler than Parallel Communication
- Lower overhead than I²C
- Easy to implement in hardware
- Reliable for short-distance communication

SPI was developed to meet these requirements.

SPI is a **synchronous serial communication protocol** that uses a shared clock generated by the master, enabling high-speed and predictable data transfers.

---

# 7. Design Goals of SPI

SPI was designed with the following objectives:

- High communication speed
- Simple hardware implementation
- Full-duplex communication
- Low protocol overhead
- Easy connection to peripheral devices
- Reliable communication over short PCB distances
- Flexible support for multiple slave devices

These characteristics make SPI one of the most widely used communication protocols in embedded systems.

---

# 8. Where SPI is Used

SPI is commonly used to interface with peripherals that require high-speed communication.

Examples include:

- External NOR Flash Memory
- EEPROM
- ADC
- DAC
- Temperature Sensors
- Pressure Sensors
- Accelerometers
- Gyroscopes
- TFT LCD Displays
- OLED Displays
- SD Cards (SPI Mode)
- Ethernet Controllers
- CAN/FDCAN Controllers
- Wireless Modules

### Automotive Examples

In automotive ECUs, SPI is often used to communicate with:

- External EEPROM
- External Flash Memory
- Sensor Interfaces
- Power Management ICs (PMICs)
- High-speed ADCs
- Safety Monitoring ICs

---

# 9. Summary

In this chapter, we learned that:

- Parallel communication is fast but requires many wires and suffers from signal skew.
- UART simplifies wiring but is asynchronous and introduces framing overhead.
- I²C reduces wiring further but has lower speed and higher protocol overhead.
- SPI was developed to provide high-speed, low-overhead, synchronous communication between a master and peripheral devices.
- SPI is now one of the most widely used communication protocols in embedded systems.

---

# 10. Key Takeaways

- Every communication protocol is designed to solve a specific problem.
- Parallel communication becomes expensive and difficult as data width increases.
- UART is simple but not ideal for high-speed peripheral communication.
- I²C is efficient for low-speed multi-device communication but has speed limitations.
- SPI combines simplicity, speed, and low overhead, making it ideal for many embedded applications.

---

# Next Chapter

**Chapter 3 – SPI Architecture**

In the next chapter, we will study:

- What SPI actually is
- Master and Slave architecture
- Shift registers
- Clock generation
- Data flow inside SPI
- Why SPI supports full-duplex communication