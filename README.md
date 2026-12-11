# SmartGate-LPC2148-Visitor-Management
Embedded C based visitor management system using LPC2148, featuring keypad authentication, RTC, LCD display, and UART communication.
## Overview:
SmartGate is an LPC2148-based visitor management system that accepts only predefined Visitor IDs stored in Flash program memory. A 4×4 keypad accepts IDs; two GPIO switches register entry and exit. The internal RTC timestamps transactions. A dedicated EINT1 switch requests password-protected RTC configuration. A 16×2 LCD is the primary local interface; UART0 provides detailed logs to a PC. 
## Objectives :
 - Validate Visitor IDs against a predefined Flash database. 
 - Register authorized entry and exit and maintain occupancy and visit duration.
 - Use EINT1 to request password-protected RTC editing through LCD and keypad.
 - Reject unauthorized IDs, duplicate entries and invalid exits.
 - Record administrator authentication and RTC changes. 
 - Display status and errors on LCD and transmit timestamped logs through UART0. 
 ## Hardware Requirements:
 - Microcontroller: LPC2148(ARM7)
 - LCD: 16x2 Character LCD
 - Keypad: 4x4 matrix keypad
 - RTC LPC2148 internal RTC
 - SW1/SW2/SW3: Entry/Exit registration/Administrator interrupt
 - UART0: Monitoring and log capture 
 - Regulated power supply
 ## Key Features
1. **Visitor ID Authentication**
   - Validates visitor IDs against predefined authorized IDs stored in internal Flash memory.
2. **Automated Entry Management**
   - SW1 is used to process visitor entry after successful ID validation.
3. **Automated Exit Management**
   - SW2 is used to process visitor exit and update visitor records.
4. **Duplicate Entry Prevention**
   - Prevents an already registered visitor from entering again without completing the previous exit.
5. **Invalid Exit Detection**
   - Rejects exit requests from visitors who are not currently registered as inside.
6. **Real-Time Occupancy Monitoring**
   - Maintains the current number of visitors inside the premises.
   - Enforces a maximum occupancy limit of 10 visitors.
7. **RTC-Based Date and Time Tracking**
   - Uses a 32.768 kHz RTC crystal to maintain real-time date and time information.
8. **Administrator Authentication**
   - Provides password-based administrator access for protected operations.
9. **RTC Configuration**
   - Allows the administrator to configure the system date and time through SW3 and the keypad.
10. **LCD-Based User Interface**
    - Displays visitor prompts, authentication results, entry and exit status, occupancy information, and error messages on a 16x2 LCD.
11. **UART-Based Event Logging**
    - Transmits visitor entry, exit, authentication, and RTC configuration events to a PC through UART0 and MAX232.
12. **Visitor Session Management**
    - Maintains visitor entry timestamps, exit timestamps, and visit duration in RAM.
13. **Input Validation**
    - Validates visitor IDs, administrator credentials, and RTC date and time values before processing.
14. **Event Logging**
    - Records important system operations with timestamps for monitoring and tracking purposes.
## Technologies Used
- **Programming Language:** Embedded C
- **Microcontroller:** LPC2148 (ARM7)
- **IDE:** Keil µVision
- **Simulation Software:** Proteus Design Suite
## System Block Diagram

```mermaid
flowchart TB
    A["4x4 Keypad"]
    B["SW1 - Entry"]
    C["SW2 - Exit"]
    D["SW3 - Admin"]

    E["LPC2148 ARM7 Microcontroller"]

    F["16x2 LCD Display"]
    G["RTC - 32.768 kHz Crystal"]
    H["Internal Flash - Visitor IDs"]
    I["RAM - Occupancy and Session Data"]
    J["UART0"]
    K["MAX232"]
    L["PC - Serial Terminal"]

    A --> E
    B --> E
    C --> E
    D --> E

    E --> F
    E <--> G
    E <--> H
    E <--> I
    E --> J
    J --> K
    K --> L
```

**Communication Configuration:**
- UART Baud Rate: 9600
- Data Format: 8N1
- RTC Crystal: 32.768 kHz
- LCD: 16x2 Character Display
  
## Pin Configuration

| Peripheral | LPC2148 Pin | Description |
|---|---|---|
| LCD D0–D7 | P0.8–P0.15 | LCD Data |
| LCD RS | P0.16 | Register Select |
| LCD EN | P0.17 | Enable |
| LCD RW | GND | Write Mode |
| Keypad Rows | P1.16–P1.19 | Row Inputs |
| Keypad Columns | P1.20–P1.23 | Column Scanning |
| SW1 | P0.18 | Visitor Entry |
| SW2 | P0.19 | Visitor Exit |
| SW3 | P0.3 / EINT1 | Admin Mode |
| UART0 TXD | P0.0 | Serial Transmission |
| UART0 RXD | P0.1 | Serial Reception |
| RTC | RTCX1, RTCX2 | 32.768 kHz Crystal |
## Working Principle
1. The visitor enters their ID using the 4×4 keypad.
2. The LPC2148 validates the ID against authorized IDs stored in Flash memory.
3. SW1 controls visitor entry, while SW2 controls visitor exit.
4. The system prevents duplicate entries, invalid exits, and entry beyond the maximum occupancy of 10.
5. The RTC maintains date and time information.
6. The LCD displays visitor status and occupancy details.
7. UART0 sends event logs to a PC through the MAX232 interface.
8. The administrator can configure RTC settings using SW3 and the keypad.

The system ensures secure visitor authentication, entry/exit management, and occupancy monitoring.
## Source Code Structure

```text
SmartGate-LPC2148/
│
├── Source_Code/
│   ├── main.c
│   ├── clock.c
│   ├── database.c
│   ├── delay.c
│   ├── gpio.c
│   ├── interrupt.c
│   ├── kpm.c
│   ├── lcd.c
│   ├── menu.c
│   ├── rtc.c
│   ├── timer.c
│   ├── uart.c
│   └── visitor.c
│
├── Header_Files/
│   ├── types.h
│   ├── defines.h
│   ├── clock.h
│   ├── database.h
│   ├── delay.h
│   ├── gpio.h
│   ├── interrupt.h
│   ├── kpm.h
│   ├── kpm_defines.h
│   ├── lcd.h
│   ├── lcd_defines.h
│   ├── menu.h
│   ├── rtc.h
│   ├── timer.h
│   ├── uart.h
│   └── visitor.h
│
├── Proteus/
│   └── circuit_diagram.pdsprj
│
├── README.md
└── .gitignore
```


## Project Images:
 ### Development setup:
<img width="864" height="1152" alt="development setup" src="https://github.com/user-attachments/assets/0aad07d7-0ee5-4611-8ffa-43bae7acf76c" />

 ### Hardware setup:
<img width="1152" height="864" alt="hardware setup " src="https://github.com/user-attachments/assets/2aad243e-5e06-44a3-b058-7cd268652f07" />

## Learning Outcomes
- Gained practical experience in Embedded C programming.
- Understood LPC2148 microcontroller architecture and GPIO interfacing.
- Learned to interface a 4×4 keypad and 16×2 LCD.
- Gained hands-on experience with UART serial communication.
- Learned RTC configuration and time management.
- Improved skills in modular programming using .c and .h files.
- Developed debugging and hardware simulation skills using Keil µVision and Proteus.
- Understood real-time visitor authentication and entry/exit management.

## Future scope:

- **External EEPROM Integration:** Store authorized visitor IDs, credentials, visitor status, and transaction history persistently.
- **Dynamic User Management:** Allow administrators to register or remove users and change passwords without reprogramming the microcontroller.
- **Wi-Fi Connectivity:** Integrate ESP8266 for authenticated cloud-based user and configuration updates.
- **Offline Synchronization:** Synchronize local EEPROM data with cloud records while supporting offline operation.
- **Cloud Monitoring:** Provide dashboards for real-time occupancy monitoring and historical visitor reports.
- **Enhanced Authentication:** Integrate RFID or individual credentials for stronger visitor identification.
- **Network Time Synchronization:** Support authenticated network-based time synchronization.

## Author

**Purnasai**

Embedded Systems Enthusiast | Aspiring Embedded Software Engineer

- **GitHub:** [PurnasaiPujari](https://github.com/PurnasaiPujari)
- **Project:** SmartGate – LPC2148 Visitor Management System

*Passionate about embedded systems, microcontrollers, and developing real-world hardware-based solutions.* 




