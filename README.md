# ESP32 Wireless Safety System

An embedded systems prototype for wireless emergency signaling and GPS-based location transmission using ESP32 and LoRa technology.

## Overview

This project explores a wireless safety communication system designed to transmit emergency signals and geographical location data using LoRa communication.

The prototype consists of a transmitter (TX) and a receiver (RX), enabling direct wireless communication without requiring internet connectivity for the LoRa communication link.

## System Architecture

```text
TRANSMITTER (TX)
ESP32 WROOM-32
    |
    +-- NEO-6M GPS Module
    +-- SX1278 RA-02 LoRa Module
    +-- SSD1306 OLED Display
    +-- TTP223 Touch Sensor
             |
             | 433 MHz LoRa Communication
             |
RECEIVER (RX)
ESP32 DevKit
    |
    +-- SX1278 RA-02 LoRa Module
    +-- SSD1306 OLED Display
```

## Hardware Components

### Transmitter
- ESP32 WROOM-32
- SX1278 RA-02 LoRa Module
- NEO-6M GPS Module
- SSD1306 OLED Display
- TTP223 Touch Sensor

### Receiver
- ESP32 DevKit
- SX1278 RA-02 LoRa Module
- SSD1306 OLED Display

## Implemented Features

- ESP32-based transmitter and receiver prototypes
- LoRa wireless packet transmission and reception
- GPS coordinate acquisition
- OLED display interfacing
- Touch sensor integration
- GPS, OLED, and LoRa integrated transmitter functionality

## Technologies Used

- Embedded C/C++
- Arduino IDE
- ESP32
- LoRa Communication
- GPS / NMEA Data Processing
- SPI and I2C Interfaces

## Hardware Prototype

### Transmitter (TX)
![NEMBIT TX](Images/tx_working.jpeg)

### Receiver (RX)
![NEMBIT RX](Images/rx_working.jpeg)

### System Architecture
![System Architecture](Images/System_Architecture.png)

## Key Features

- **ESP32-Based Embedded System:** Microcontroller-based wireless safety prototype.
- **LoRa Communication:** Direct wireless communication between TX and RX units using SX1278 RA-02 modules.
- **GPS Location Tracking:** NEO-6M GPS module for geographical coordinate acquisition.
- **SOS Trigger:** Touch-based emergency signal activation using TTP223.
- **Real-Time Display:** SSD1306 OLED displays GPS status and system information.
- **Internet-Independent Communication:** LoRa communication operates without requiring internet connectivity.
- **Dual-Unit Architecture:** Separate transmitter and receiver units for emergency signaling.

## Future Development

- Receiver acknowledgment (ACK) and delivery confirmation
- One-to-many LoRa communication
- GSM-based emergency SMS alerts
- Motion monitoring using MPU6050
- Health monitoring using MAX30102
- Battery monitoring and power optimization
- Custom PCB development
- Wearable enclosure integration

## Project Status

**Prototype Development – Ongoing**

This project is under active development. Future features are planned and have not yet been fully implemented or validated.

## Author

Rahul Kumar

Electronics and Communication Engineering (ECE)
