1. Hardware connection
        ↓
2. Configure GPIO pins
        ↓
3. Enable SPI peripheral clock
        ↓
4. Get SPI peripheral address
        ↓
5. Configure SPI
        ├── Master / Slave
        ├── Data size
        ├── Baud rate
        ├── CPOL
        ├── CPHA
        ├── First bit
        └── NSS / CS
        ↓
6. Enable SPI
        ↓
7. Select F4 Slave
        └── CS = LOW
        ↓
8. Start SPI transfer
        └── CSTART
        ↓
9. Wait until TX FIFO has space
        ↓
10. Write data to TXDR
        ↓
11. Wait until RX data is available
        ↓
12. Read RXDR
        ↓
13. Wait for End Of Transfer
        ↓
14. CS = HIGH
        ↓
15. Message completed