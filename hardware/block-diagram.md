# Lead Detector - Hardware Block Diagram

## System Architecture Overview

```
┌─────────────────────────────────────────────────────────────────┐
│                    LEAD DETECTOR SYSTEM                         │
└─────────────────────────────────────────────────────────────────┘

                         ┌──────────────────┐
                         │   POWER SYSTEM   │
                         └──────────────────┘
                                 │
                    ┌────────────┴────────────┐
                    │                        │
              ┌─────▼────┐            ┌─────▼────┐
              │  9V Batt │            │  Volt.   │
              │          │            │  Reg.    │
              │ (Main)   │            │  (5V)    │
              └─────┬────┘            └─────┬────┘
                    │                      │
        ┌───────────┴──────────────────────┴───────────┐
        │                                               │
        │       ┌──────────────────────────────┐        │
        │       │   MICROCONTROLLER UNIT       │        │
        │       │  (Arduino Uno/Nano - ATmega) │        │
        │       │                              │        │
        │       │  • 14 Digital I/O pins       │        │
        │       │  • 6 Analog Input pins       │        │
        │       │  • UART Serial (RX/TX)       │        │
        │       │  • SPI Interface             │        │
        │       │  • I2C Interface             │        │
        │       └──────────────────────────────┘        │
        │                    │                          │
        └────────────────────┼──────────────────────────┘
                             │
         ┌───────────────────┼───────────────────┐
         │                   │                   │
         │                   │                   │
    ┌────▼─────┐        ┌───▼────┐         ┌──▼──────┐
    │  SENSOR  │        │ DISPLAY │         │WIRELESS │
    │ SYSTEM   │        │ SYSTEM  │         │ COMM.   │
    │          │        │         │         │         │
    └────┬─────┘        └───┬────┘         └──┬──────┘
         │                  │                  │
         │                  │                  │


╔════════════════════════════════════════════════════════════════════╗
║                         DETAILED SUBSYSTEMS                        ║
╚════════════════════════════════════════════════════════════════════╝

┌─────────────────────────────────────────────────────────────────┐
│                     1. SENSOR INTERFACE                         │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  Water Sample Input (15-20 mL)                                 │
│          │                                                      │
│          ▼                                                      │
│  ┌──────────────────────────────────────┐                     │
│  │    Electrochemical Measurement Cell  │                     │
│  │                                      │                     │
│  │  ┌──────────────┐   ┌────────────┐  │                     │
│  │  │   Lead ISE   │   │ Reference  │  │                     │
│  │  │  Electrode   │◄──┤ Electrode  │  │                     │
│  │  │   (Pb²⁺)     │   │  (Ag/AgCl) │  │                     │
│  │  └──────────────┘   └────────────┘  │                     │
│  │         │                  │         │                     │
│  │    Potential Diff: ~50-150 mV        │                     │
│  │         │                  │         │                     │
│  │    E = (59/n) × log(Pb²⁺)            │                     │
│  └──────────────────────────────────────┘                     │
│          │                                                      │
│          ▼                                                      │
│  ┌──────────────────────────────────┐                         │
│  │   Signal Conditioning Circuit    │                         │
│  │                                  │                         │
│  │  ┌────────────┐ ┌────────────┐  │                         │
│  │  │ Op-Amp     │ │ Low-Pass   │  │                         │
│  │  │ Buffer     │─┤ Filter     │  │                         │
│  │  │ (TL072)    │ │ (1kHz cutoff) │                         │
│  │  └────────────┘ └────────────┘  │                         │
│  │                                  │                         │
│  └──────────────────────────────────┘                         │
│          │                                                      │
│          ▼                                                      │
│  ┌──────────────────────────────┐                             │
│  │   ADC Input (Analog Pin A0)  │                             │
│  │   • 10-bit resolution        │                             │
│  │   • 0-5V input range         │                             │
│  │   • Reads every 1 second     │                             │
│  └──────────────────────────────┘                             │
│          │                                                      │
│          ▼ (To Microcontroller)                                │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│                  2. MICROCONTROLLER CORE (MCU)                  │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌──────────────────────────────────────────────────────────┐  │
│  │          ARDUINO UNO / NANO (ATmega328P)                │  │
│  │                                                          │  │
│  │  ┌──────────────────────────────────────────┐           │  │
│  │  │   ADC Module (Analog-to-Digital)         │           │  │
│  │  │   • Reads electrode voltage (A0)         │           │  │
│  │  │   • 10-bit precision (0-1023)            │           │  │
│  │  │   • Reference voltage: 5V                │           │  │
│  │  └───────────────────┬──────────────────────┘           │  │
│  │                      │                                  │  │
│  │  ┌──────────────────────────────────────────┐           │  │
│  │  │   Processing Engine                      │           │  │
│  │  │   • Nernst Equation Calculation          │           │  │
│  │  │   • Two-point Calibration                │           │  │
│  │  │   • Moving Average Filter                │           │  │
│  │  │   • Measurement Validation               │           │  │
│  │  └───────────────────┬──────────────────────┘           │  │
│  │                      │                                  │  │
│  │  ┌──────────────────────────────────────────┐           │  │
│  │  │   Internal Flash Memory (32KB)           │           │  │
│  │  │   • Firmware code (~15KB)                │           │  │
│  │  │   • Calibration data                     │           │  │
│  │  │   • Sensor parameters                    │           │  │
│  │  └──────────────────────────────────────────┘           │  │
│  │                                                          │  │
│  │  ┌──────────────────────────────────────────┐           │  │
│  │  │   Internal SRAM (2KB)                    │           │  │
│  │  │   • Runtime variables                    │           │  │
│  │  │   • Measurement buffers                  │           │  │
│  │  └──────────────────────────────────────────┘           │  │
│  │                                                          │  │
│  │  ┌──────────────────────────────────────────┐           │  │
│  │  │   Internal EEPROM (1KB)                  │           │  │
│  │  │   • Calibration constants                │           │  │
│  │  │   • Measurement history                  │           │  │
│  │  └──────────────────────────────────────────┘           │  │
│  │                                                          │  │
│  │  Pinout Summary:                                        │  │
│  │  ┌────────────────────────────────┐                     │  │
│  │  │ Digital I/O (0-13)             │                     │  │
│  │  │ • Pin 2: LCD RS                │                     │  │
│  │  │ • Pin 3: LCD E                 │                     │  │
│  │  │ • Pin 4-7: LCD Data            │                     │  │
│  │  │ • Pin 8: Alarm LED             │                     │  │
│  │  │ • Pin 0,1: Serial RX/TX        │                     │  │
│  │  │ • Pin 10: HC-05 RX             │                     │  │
│  │  │ • Pin 11: HC-05 TX             │                     │  │
│  │  │                                │                     │  │
│  │  │ Analog Input (A0-A5)           │                     │  │
│  │  │ • A0: Electrode Voltage        │                     │  │
│  │  │ • A1: Battery Voltage Monitor  │                     │  │
│  │  │ • A2: Reference (1.1V internal)│                     │  │
│  │  └────────────────────────────────┘                     │  │
│  │                                                          │  │
│  └──────────────────────────────────────────────────────────┘  │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│                    3. DISPLAY SYSTEM (LCD)                      │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  MCU Digital Pins (GPIO)                                        │
│       │                                                         │
│       ├─ Pin 2 ─────────────────┐                              │
│       ├─ Pin 3 ─────────────────┤                              │
│       ├─ Pin 4 ─────────────────┤                              │
│       ├─ Pin 5 ─────────────────┼─► ┌──────────────────────┐  │
│       ├─ Pin 6 ─────────────────┤   │   16x2 LCD Display   │  │
│       ├─ Pin 7 ─────────────────┤   │  (HD44780 based)     │  │
│       │                         │   │                      │  │
│       └─ GND ──────────────────┤   │  Line 1: [Pb] μg/L   │  │
│                                │   │  Line 2: Status/Batt │  │
│          5V from Voltage Reg ─►└───┤  Contrast Control    │  │
│                                    │  (10k Potentiometer) │  │
│                                    └──────────────────────┘  │
│                                                                 │
│  Display Refresh Rate: Every 1 second                           │
│  Format:                                                        │
│  ┌────────────────────────────┐                                │
│  │ Pb: 12.5 μg/L  READY       │                                │
│  │ Batt: 85%      Meas: 0042  │                                │
│  └────────────────────────────┘                                │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│                  4. WIRELESS COMMUNICATION                      │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  MCU Serial UART (Software Serial)                              │
│     Pin 10 (RX) ◄───┐                                           │
│     Pin 11 (TX) ───►│                                           │
│                     │                                           │
│                     ▼                                           │
│  ┌──────────────────────────────┐                              │
│  │    HC-05 Bluetooth Module    │                              │
│  │                              │                              │
│  │  ┌──────────────────────┐    │                              │
│  │  │ Bluetooth Transceiver│    │                              │
│  │  │ (Built-in SPP)       │    │                              │
│  │  └──────────────────────┘    │                              │
│  │  • Protocol: Bluetooth v2.1  │                              │
│  │  • Range: ~10m               │                              │
│  │  • Baud Rate: 9600           │                              │
│  │  • Power: 3.3V               │                              │
│  │  • State LED (Blue)           │                              │
│  │                              │                              │
│  │  ┌──────────────────────┐    │                              │
│  │  │ Level Shifter (3.3V) │    │                              │
│  │  │ (Internal/External)  │    │                              │
│  │  └──────────────────────┘    │                              │
│  │  (Converts 5V to 3.3V)       │                              │
│  │                              │                              │
│  └──────────────────────────────┘                              │
│           │           │                                        │
│           │           │                                        │
│           │ Antenna   │                                        │
│           │           ▼                                        │
│           │      [~2.4 GHz]                                    │
│           │                                                    │
│           ▼                                                    │
│      Mobile Phone/Tablet                                       │
│      (Android/iOS App)                                         │
│      • Real-time data sync                                     │
│      • Historical logging                                      │
│      • PDF reports                                             │
│                                                                 │
│  Data Format (JSON over Bluetooth):                            │
│  {                                                              │
│    "lead_conc": 12.5,                                          │
│    "unit": "μg/L",                                             │
│    "timestamp": "2026-05-05T13:45:30Z",                        │
│    "battery": 85,                                              │
│    "status": "OK"                                              │
│  }                                                              │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│                  5. POWER MANAGEMENT SYSTEM                     │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌──────────────┐                                              │
│  │   9V Battery │                                              │
│  │  (Alkaline)  │                                              │
│  │  1400 mAh    │                                              │
│  └────────┬─────┘                                              │
│           │                                                    │
│           ├──► ┌─────────────────┐    ┌──────────────────┐   │
│           │    │ Power Switch    │    │ Battery Indicator│   │
│           │    │ (Manual ON/OFF) │    │ LED (Green)      │   │
│           │    └─────────────────┘    └──────────────────┘   │
│           │                                                    │
│           ▼                                                    │
│  ┌──────────────────────────────┐                              │
│  │   Linear Voltage Regulator   │                              │
│  │   (LM7805 or AMS1117)        │                              │
│  │                              │                              │
│  │   Input:  9V (unregulated)   │                              │
│  │   Output: 5V, 1A max         │                              │
│  │                              │                              │
│  │   Bypass Caps:               │                              │
│  │   • 100μF (input)            │                              │
│  │   • 10μF (output)            │                              │
│  └────────────┬─────────────────┘                              │
│               │                                                │
│        ┌──────┴──────┬──────────┬──────────┐                  │
│        │             │          │          │                  │
│        ▼             ▼          ▼          ▼                  │
│      MCU          LCD        HC-05      Sensor                │
│     +5V           +5V        +3.3V      Signal                │
│     GND           GND        (via reg)  Cond.                 │
│                                        Circuit                │
│                                                                 │
│  Battery Monitoring (Analog Pin A1):                          │
│  • 1M/1M voltage divider                                      │
│  • Measures 0-9V on 0-5V ADC range                           │
│  • Calculates remaining capacity                              │
│  • Alerts when voltage drops below 7V                         │
│                                                                 │
│  Power Consumption:                                            │
│  ┌────────────────────────────────┐                          │
│  │ Active Measurement:   ~80 mA    │                          │
│  │ Idle (Display on):    ~25 mA    │                          │
│  │ Standby (Display off):~10 mA    │                          │
│  │ Sleep:                ~2 mA     │                          │
│  │                                 │                          │
│  │ Battery Life:                   │                          │
│  │ • 40-60 measurements per charge │                          │
│  │ • ~20 hours of continuous idle  │                          │
│  └────────────────────────────────┘                          │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│                    6. COMPLETE PIN MAPPING                      │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  DIGITAL PINS (0-13):                                          │
│  ├─ D0  (RX)  ◄─── Serial Console (USB-to-Serial adapter)    │
│  ├─ D1  (TX)  ───► Serial Console                              │
│  ├─ D2       ◄───► LCD RS (Register Select)                   │
│  ├─ D3       ◄───► LCD Enable (E)                             │
│  ├─ D4       ◄───► LCD Data D4                                │
│  ├─ D5       ◄───► LCD Data D5                                │
│  ├─ D6       ◄───► LCD Data D6                                │
│  ├─ D7       ◄───► LCD Data D7                                │
│  ├─ D8       ──► Alarm LED (optional)                         │
│  ├─ D9       ◄──► [Reserved for future use]                  │
│  ├─ D10      ◄─── HC-05 RX (Software Serial RX)             │
│  ├─ D11      ───► HC-05 TX (Software Serial TX)             │
│  ├─ D12      ◄──► [Reserved for future use]                  │
│  └─ D13      ──► Built-in LED                                │
│                                                                 │
│  ANALOG PINS (A0-A5):                                          │
│  ├─ A0 (ADC0) ◄─── Electrode Voltage (0-5V)                 │
│  ├─ A1 (ADC1) ◄─── Battery Voltage Monitor (0-9V via divider)│
│  ├─ A2 (ADC2) ◄─── [Reserved - could be temp sensor]        │
│  ├─ A3 (ADC3) ◄──► [Reserved for future use]                │
│  ├─ A4 (SDA)  ◄──► I2C Data (future expansion)               │
│  └─ A5 (SCL)  ◄──► I2C Clock (future expansion)              │
│                                                                 │
│  POWER PINS:                                                   │
│  ├─ VCC   (+5V from regulator)                                │
│  ├─ GND   (Ground/Reference)                                  │
│  ├─ AREF  (Analog Reference - 5V)                            │
│  └─ IOREF (IO Voltage Reference)                             │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘


┌─────────────────────────────────────────────────────────────────┐
│              7. COMPLETE CIRCUIT CONNECTIVITY MAP                │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│                        ┌─────────────┐                         │
│                        │   9V Batt   │                         │
│                        └────────┬────┘                         │
│                                 │                             │
│                         ┌───────┴────────┐                    │
│                         │                │                    │
│                    ┌────▼──┐      ┌──────▼────┐              │
│                    │ Switch│      │ LM7805    │              │
│                    └────┬──┘      │ Voltage   │              │
│                         │        │ Regulator │              │
│                         │        └──────┬─────┘              │
│                         │               │                    │
│                    ┌────────────────────┼──────────────┐     │
│                    │                    │              │     │
│              5V Supply Bus          3.3V for HC-05     │     │
│                    │                    │              │     │
│        ┌───────────┼────┬──────┬────────┤              │     │
│        │           │    │      │        │              │     │
│        ▼           ▼    ▼      ▼        ▼              │     │
│     ┌─────┐    ┌─────┐ ┌───┐ ┌────┐ ┌──────┐         │     │
│     │MCU  │    │LCD  │ │Op │ │HC- │ │ Other│         │     │
│     │VCC  │    │VCC  │ │Amp│ │05  │ │Comps │         │     │
│     └──┬──┘    └──┬──┘ └─┬─┘ └────┘ └──────┘         │     │
│        │         │      │                             │     │
│        └─────────┼──────┴─────────────────────────────┤     │
│                  │                                    │     │
│              GND Bus                                  │     │
│                  │                                    │     │
│        ┌─────────┼──────┬──────┬────────┬───┐        │     │
│        │         │      │      │        │   │        │     │
│        ▼         ▼      ▼      ▼        ▼   ▼        │     │
│     ┌─────┐    ┌──┐ ┌────┐ ┌────┐ ┌──────┐ ├───┐   │     │
│     │MCU  │    │LCD│ │HC- │ │Op  │ │Other │ │Batt│   │     │
│     │GND  │    │GND│ │05  │ │Amp │ │  Comp│ │ GND│   │     │
│     └─────┘    └──┘ │GND │ │GND │ │GND   │ └───┘   │     │
│                     └────┘ └────┘ └──────┘          │     │
│                                                      │     │
│                      Common Ground                  │     │
│                      Reference Point                │     │
│                                                      │     │
│                      To All Circuits                │     │
│                                                      │     │
└──────────────────────────────────────────────────────────────┘


╔════════════════════════════════════════════════════════════════════╗
║                    SIGNAL FLOW DIAGRAM                             ║
╚════════════════════════════════════════════════════════════════════╝

Water Sample
     │
     ▼
  Electrodes (ISE + Reference)
     │
     ├─► Potential Difference (~50-150 mV)
     │
     ▼
  Signal Conditioning (Op-Amp Buffer + Filter)
     │
     ├─► Voltage: 0-5V (proportional to [Pb])
     │
     ▼
  Arduino ADC (Pin A0)
     │
     ├─► 10-bit digital value (0-1023)
     │
     ▼
  Processing Engine
     │
     ├─► Calibration constants applied
     ├─► Nernst equation: [Pb] = (V - V₀) / m
     ├─► Moving average filter
     ├─► Validation checks
     │
     ▼
  Lead Concentration Calculated (μg/L)
     │
     ├─► Display System
     │   └─► LCD shows: "Pb: 12.5 μg/L"
     │
     ├─► Wireless System
     │   └─► HC-05 Bluetooth sends JSON
     │
     ├─► Memory
     │   └─► EEPROM stores: timestamp, value
     │
     └─► Serial Port
         └─► PC receives raw data for logging


╔════════════════════════════════════════════════════════════════════╗
║                      BILL OF MATERIALS (BOM)                       ║
╚════════════════════════════════════════════════════════════════════╝

MICROCONTROLLER & LOGIC:
├─ Arduino Uno/Nano (ATmega328P)          1×    $12-15
├─ USB-to-Serial Adapter (FTDI or CH340)  1×    $3-5
├─ Breadboard (830 points)                1×    $5-8
├─ Jumper Wires (M/M, 40-pack)            1×    $3-5
└─ Resistor Assortment (0.25W, 10Ω-1MΩ)  1×    $5-8

SENSOR & ELECTROCHEMISTRY:
├─ Lead-Selective ISE Electrode            1×    $35-50
├─ Ag/AgCl Reference Electrode             1×    $15-25
├─ Electrode Interface Board (optional)    1×    $10-15
├─ Op-Amp (TL072 or NE5532)               1×    $2-4
├─ Capacitors (assorted: 10μF-100μF)      5×    $2-3
├─ Resistors (1MΩ for buffer)             2×    $0.50
└─ Low-Pass Filter Components              1×    $3-5

DISPLAY & USER INTERFACE:
├─ 16x2 LCD Display (HD44780)              1×    $3-5
├─ Potentiometer (10k, for contrast)       1×    $1-2
├─ Alarm LED (Red, 5mm)                    1×    $0.50
├─ LED Resistor (220Ω, 0.25W)             1×    $0.50
└─ Push Button (for mode switching)        1×    $1-2

WIRELESS COMMUNICATION:
├─ HC-05 Bluetooth Module                  1×    $5-8
├─ Capacitors (3.3V regulation)            2×    $0.50
├─ Resistor (voltage divider)              2×    $0.50
└─ Antenna (built-in or external)          1×    incl

POWER MANAGEMENT:
├─ 9V Alkaline Battery                     1×    $3-5
├─ 9V Battery Clip Connector               1×    $1-2
├─ Toggle Switch (ON/OFF)                  1×    $1-2
├─ Linear Voltage Regulator (LM7805)       1×    $1-2
├─ Electrolytic Capacitors:
│  ├─ 100μF/16V (input bypass)             1×    $0.50
│  └─ 10μF/16V (output bypass)             1×    $0.50
├─ Voltage Divider (1MΩ resistors)         2×    $0.50
└─ Status LED (Green, optional)            1×    $0.50

ENCLOSURE & MECHANICAL:
├─ Plastic Enclosure (project box)         1×    $8-12
├─ 3D-printed bezel (optional)             1×    $0-5
├─ Electrode holder/cap                    1×    $5-8
├─ Sample cuvette (10-20 mL)              1×    $2-3
├─ Cable glands (waterproof)              2×    $2-3
├─ Mounting hardware (screws, etc)        1×    $2-3
└─ Foam/padding for shipping               1×    $2-3

CALIBRATION & TESTING:
├─ 1.0 μg/L Lead Standard Solution         1×    $15-20
├─ 10.0 μg/L Lead Standard Solution        1×    $15-20
├─ Distilled Water (1L)                    1×    $2-3
├─ Test tubes (polypropylene)              6×    $2-3
└─ Pipettes (10mL & 1mL)                   2×    $3-5

OPTIONAL ACCESSORIES:
├─ Temperature Sensor (DS18B20)            1×    $2-3
├─ Humidity Sensor (DHT22)                 1×    $5-7
├─ Real-Time Clock (DS3231)                1×    $3-5
├─ OLED Display (128x64)                   1×    $5-8
└─ SD Card Module (data logging)           1×    $3-5

─────────────────────────────────────────────
TOTAL MINIMUM COST (All Essential):       ~$130-190
TOTAL WITH OPTIONAL ITEMS:                ~$200-280


╔════════════════════════════════════════════════════════════════════╗
║              CONNECTOR & INTERFACE PINOUT DETAILS                  ║
╚════════════════════════════════════════════════════════════════════╝

LCD Display (16x2 - HD44780):
Pin 1  - VSS (GND)
Pin 2  - VDD (5V)
Pin 3  - V0 (Contrast - to 10k pot wiper)
Pin 4  - RS (Register Select) → Arduino D2
Pin 5  - RW (Read/Write) → GND (write mode)
Pin 6  - E (Enable) → Arduino D3
Pin 7  - D0 (Data) → NC (4-bit mode)
Pin 8  - D1 (Data) → NC (4-bit mode)
Pin 9  - D2 (Data) → NC (4-bit mode)
Pin 10 - D3 (Data) → NC (4-bit mode)
Pin 11 - D4 (Data) → Arduino D4
Pin 12 - D5 (Data) → Arduino D5
Pin 13 - D6 (Data) → Arduino D6
Pin 14 - D7 (Data) → Arduino D7

HC-05 Bluetooth Module:
Pin 1  - GND
Pin 2  - VCC (3.3V - from voltage divider or separate regulator)
Pin 3  - TX (to Arduino D10 via level shifter or direct)
Pin 4  - RX (to Arduino D11 via level shifter)
Pin 5  - KEY (GND for normal operation, HIGH for AT command mode)
Pin 6  - STATE (Status output)

Electrode Connector (depends on electrode type):
Option 1 - BNC Connector:
├─ Center pin → Signal to Op-Amp input
└─ Shield → GND

Option 2 - Banana Connectors:
├─ Red → ISE (Pb-selective)
└─ Black → Reference (Ag/AgCl)

9V Battery Connector:
├─ Red clip → 9V positive
└─ Black clip → GND


╔════════════════════════════════════════════════════════════════════╗
║                    OPERATIONAL FLOW DIAGRAM                        ║
╚════════════════════════════════════════════════════════════════════╝

INITIALIZATION SEQUENCE:
   Power ON
      ▼
   Voltage Regulator stabilizes
      ▼
   MCU boots (bootloader ~0.5s)
      ▼
   Arduino sketch loads from flash
      ▼
   Initialize I/O pins
      ▼
   Initialize LCD display
      ▼
   Initialize Serial UART (9600 baud)
      ▼
   Initialize Bluetooth HC-05
      ▼
   Load calibration constants from EEPROM
      ▼
   Display splash screen on LCD
      ▼
   Ready for user commands


MEASUREMENT SEQUENCE:
   User triggers measurement (command "M")
      ▼
   Display: "Measuring..."
      ▼
   ADC reads Pin A0 (50 times, 1 per 100ms)
      ▼
   Calculate moving average (50 samples)
      ▼
   Apply Nernst equation with calibration constants
      ▼
   Calculate lead concentration [Pb]
      ▼
   Validate result (within range check)
      ▼
   Update display with result
      ▼
   Send via Bluetooth to mobile app (JSON)
      ▼
   Save to EEPROM (timestamp + value)
      ▼
   Ready for next command


CALIBRATION SEQUENCE:
   User triggers calibration (command "C")
      ▼
   Display: "Enter Standard 1: 1.0 μg/L"
      ▼
   User places 1.0 μg/L standard solution
      ▼
   ADC reads voltage (50 samples, average)
      ▼
   Store as V1 and conc1 (1.0 μg/L)
      ▼
   Display: "Enter Standard 2: 10.0 μg/L"
      ▼
   User places 10.0 μg/L standard solution
      ▼
   ADC reads voltage (50 samples, average)
      ▼
   Store as V2 and conc2 (10.0 μg/L)
      ▼
   Calculate calibration slope: m = (V2-V1)/(log(conc2)-log(conc1))
      ▼
   Calculate intercept: b = V1 - m*log(conc1)
      ▼
   Save m and b to EEPROM
      ▼
   Display: "Calibration Complete"
      ▼
   Ready for measurements


═══════════════════════════════════════════════════════════════════════════

This block diagram provides a complete overview of your Lead Detector hardware system,
showing all major components, their interconnections, signal flows, and operational
sequences. Use this for reference during assembly, troubleshooting, and expansion.

For detailed component specifications, see hardware/BOM.md
For assembly instructions, see hardware/assembly-guide.md
For schematic diagrams, see hardware/schematics/
