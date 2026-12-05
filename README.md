# ESP32 Wireless Safety System

An embedded systems prototype for wireless emergency signaling and GPS-based location transmission using ESP32, LoRa, and GSM technologies.

## Overview

This project explores a wireless safety communication system designed to transmit emergency signals and geographical location data using LoRa communication and GSM-based cellular connectivity.

The prototype consists of a transmitter (TX) and a receiver (RX). The LoRa communication link enables direct wireless communication between the two units without requiring internet connectivity. The GSM module provides cellular communication capabilities for emergency SMS alerts.

The system integrates GPS-based location acquisition, wireless communication, and real-time status monitoring through an OLED display.

## System Architecture

```text
TRANSMITTER (TX)
ESP32 WROOM-32
    |
    +-- NEO-6M GPS Module
    |       |
    |       +-- Geographical Coordinates
    |       +-- GPS Status
    |
    +-- SX1278 RA-02 LoRa Module
    |       |
    |       +-- 433 MHz Wireless Communication
    |
    +-- SIM900A GSM Module
    |       |
    |       +-- Cellular Communication
    |       +-- Emergency SMS Alerts
    |
    +-- SSD1306 OLED Display
    |
    +-- TTP223 Touch Sensor
            |
            +-- Emergency Signal Trigger

            |
            | 433 MHz LoRa Communication
            |
RECEIVER (RX)
ESP32 DevKit
    |
    +-- SX1278 RA-02 LoRa Module
    |
    +-- SSD1306 OLED Display
    |
    +-- Emergency Signal Reception
```

## Hardware Components

### Transmitter (TX)

- ESP32 WROOM-32 Microcontroller
- SX1278 RA-02 LoRa Module (433 MHz)
- NEO-6M GPS Module
- SIM900A GSM Module
- SSD1306 OLED Display (0.96-inch)
- TTP223 Touch Sensor

### Receiver (RX)

- ESP32 DevKit
- SX1278 RA-02 LoRa Module (433 MHz)
- SSD1306 OLED Display (0.96-inch)

## Implemented Features

- ESP32-based transmitter and receiver prototypes
- LoRa wireless packet transmission and reception
- GPS coordinate acquisition using the NEO-6M module
- OLED display interfacing for system status monitoring
- Touch sensor integration for emergency signal triggering
- GPS, OLED, and LoRa integrated transmitter functionality
- GSM module included in the transmitter hardware architecture for cellular communication

## Technologies Used

- Embedded C/C++
- Arduino IDE
- ESP32 Microcontroller
- LoRa Communication
- GSM / Cellular Communication
- GPS / NMEA Data Processing
- SPI and I2C Interfaces
- UART Serial Communication

## Hardware Prototype

### Transmitter (TX)

![TX Prototype](./Images/tx_working.jpeg)

### Receiver (RX)

![RX Prototype](./Images/rx_working.jpeg)

### System Architecture

![System Architecture](./Images/System_Architecture.png)

## Key Features

- **ESP32-Based Embedded System:** Microcontroller-based wireless safety prototype.
- **LoRa Communication:** Direct wireless communication between TX and RX units using SX1278 RA-02 modules.
- **GPS Location Tracking:** NEO-6M GPS module for geographical coordinate acquisition.
- **GSM Connectivity:** SIM900A module for cellular communication and emergency SMS functionality.
- **SOS Trigger:** Touch-based emergency signal activation using the TTP223 sensor.
- **Real-Time Display:** SSD1306 OLED displays GPS status and system information.
- **Internet-Independent LoRa Communication:** Direct TX-to-RX communication without requiring internet connectivity.
- **Dual-Unit Architecture:** Separate transmitter and receiver units for emergency signaling.
- **Multi-Communication Architecture:** Integration of LoRa and GSM communication technologies.

## Future Development

- GSM-based emergency SMS alert implementation and validation
- Receiver acknowledgment (ACK) and delivery confirmation
- One-to-many LoRa communication
- Motion monitoring using MPU6050
- Health monitoring using MAX30102
- Battery monitoring and power optimization
- Custom PCB development
- Wearable enclosure integration

## Project Status

**Prototype Development – Ongoing**

The project is under active development. GPS, OLED, and LoRa functionality have been prototyped. GSM-based emergency communication and additional system features are part of the ongoing development and validation process.

## Author

Rahul Kumar

Electronics and Communication Engineering (ECE)
