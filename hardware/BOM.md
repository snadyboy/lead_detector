# Hardware Documentation - Lead Detector

## Bill of Materials (BOM)

### Core Components

| Part # | Component | Quantity | Unit Cost | Total Cost | Supplier |
|--------|-----------|----------|-----------|-----------|----------|
| 1 | Arduino Uno/Nano | 1 | $10-15 | $10-15 | Amazon, eBay, Aliexpress |
| 2 | Lead-Selective ISE Electrode | 1 | $35-50 | $35-50 | Hanna Instruments, Orion |
| 3 | Reference Electrode (Ag/AgCl) | 1 | $15-25 | $15-25 | Cole-Parmer, Lab.com |
| 4 | 16x2 LCD Display (I2C) | 1 | $3-5 | $3-5 | Amazon, Aliexpress |
| 5 | HC-05 Bluetooth Module | 1 | $5-8 | $5-8 | Amazon, eBay |
| 6 | 10kΩ Resistors | 10 | $0.10 | $1.00 | Any electronics supplier |
| 7 | 1MΩ Resistors | 5 | $0.15 | $0.75 | Any electronics supplier |
| 8 | 100nF Capacitors | 5 | $0.10 | $0.50 | Any electronics supplier |
| 9 | 10μF Capacitors | 3 | $0.15 | $0.45 | Any electronics supplier |
| 10 | Header Pins/Connectors | 1 | $2 | $2 | Any electronics supplier |
| 11 | Breadboard (830 points) | 1 | $3-5 | $3-5 | Amazon, Aliexpress |
| 12 | Jumper Wires (Male-Male) | 1 pack | $2 | $2 | Amazon, Aliexpress |
| 13 | USB Cable (Type A-B) | 1 | $2-3 | $2-3 | Any electronics supplier |
| 14 | 9V Battery + Holder | 1 | $2 | $2 | Any electronics supplier |
| 15 | On/Off Switch | 1 | $0.50 | $0.50 | Any electronics supplier |
| 16 | LED (Red, 3mm) | 3 | $0.10 | $0.30 | Any electronics supplier |
| 17 | 220Ω Resistors | 3 | $0.10 | $0.30 | Any electronics supplier |

**Subtotal Electronics: $80-130**

### Mechanical/Physical Components

| Part # | Component | Quantity | Unit Cost | Total Cost | Supplier |
|--------|-----------|----------|-----------|-----------|----------|
| 18 | Plastic Enclosure Case | 1 | $5-10 | $5-10 | Amazon, Digikey |
| 19 | Sample Chamber (Plastic) | 1 | $2-3 | $2-3 | Laboratory supply |
| 20 | Electrode Holder/Stand | 1 | $3-5 | $3-5 | 3D print (PLA) |
| 21 | Cable Glands | 2 | $1 | $2 | Hardware store |
| 22 | Mounting Brackets | 2 | $2 | $4 | Hardware store |

**Subtotal Mechanical: $16-27**

### Calibration Standards & Reagents

| Part # | Component | Quantity | Unit Cost | Total Cost | Notes |
|--------|-----------|----------|-----------|-----------|-------|
| 23 | Lead Standard 10 μg/L | 1 | $15 | $15 | Hanna Instruments |
| 24 | Lead Standard 50 μg/L | 1 | $15 | $15 | Hanna Instruments |
| 25 | Buffer Solution pH 7.0 | 1 | $5 | $5 | For electrode maintenance |

**Subtotal Calibration: $35**

### **TOTAL ESTIMATED COST: $131-192**

---

## Circuit Diagram Overview

```
Arduino Connections:
├── A0 : Lead ISE Sensor Input (with 1MΩ protective resistor)
├── A1 : Reference Electrode Input
├── A2 : Battery Voltage Monitoring
├── Pin 2-5 : LCD Data Lines (D4-D7)
├── Pin 11 : LCD Enable
├── Pin 12 : LCD Register Select
├── Pin 13 : Status LED
├── Pin 10-11 : Bluetooth RX/TX (SoftwareSerial)
└── GND, 5V : Power distribution

Sensor Circuit:
├── Lead ISE → 1MΩ resistor → Arduino A0 → GND
├── Reference Electrode → Arduino A1 → GND
└── Shield Ground to Arduino GND

LCD Circuit (I2C):
├── SDA → Arduino A4
├── SCL → Arduino A5
├── VCC → 5V
└── GND → GND

Bluetooth (HC-05):
├── VCC → 5V (with voltage divider)
├── GND → GND
├── TX → Arduino Pin 10
└── RX → Arduino Pin 11 (with voltage divider)

Power:
├── 9V Battery (+) → On/Off Switch → Arduino VIN
├── 9V Battery (-) → GND
└── USB → Arduino for programming
```

---

## Sensor Specifications

### Lead-Selective Electrode (ISE)
- **Model Examples**: Hanna HI4104, Orion 9682BNWP
- **Measurement Range**: 0.5 - 1000 μg/L Pb²⁺
- **Response Time**: 30-120 seconds to 90% response
- **Slope**: ~28-30 mV per decade
- **Temperature Range**: 5-40°C
- **Electrode Lifetime**: 200-400 measurements typically

### Reference Electrode (Ag/AgCl)
- **Type**: Double-junction reference
- **Output**: Stable ~+200 mV
- **Purpose**: Maintains constant reference potential
- **Maintenance**: Keep in 3.3M KCl storage solution

---

## Assembly Instructions

### Step 1: Prepare Breadboard
1. Place Arduino Uno on breadboard
2. Connect power rails (+5V, GND)
3. Add 9V battery with on/off switch

### Step 2: Connect Sensors
1. **Lead ISE Sensor**:
   - Connect BNC connector to 1MΩ protective resistor
   - Connect resistor to Arduino A0
   - Ground to GND rail

2. **Reference Electrode**:
   - Connect directly to Arduino A1
   - Ground to GND rail

### Step 3: LCD Display
1. Connect 16x2 LCD to Arduino:
   - RS → Pin 12
   - EN → Pin 11
   - D4 → Pin 5
   - D5 → Pin 4
   - D6 → Pin 3
   - D7 → Pin 2

### Step 4: Bluetooth Module (HC-05)
1. Connect power with voltage divider (5V → 1k → 3.3V for RX)
2. Connect RX to Arduino Pin 10
3. Connect TX to Arduino Pin 11
4. Add 1000μF capacitor across VCC/GND for stability

### Step 5: Status LED
1. Connect LED + to Arduino Pin 13 (through 220Ω resistor)
2. Connect LED - to GND

---

## Protective Circuit Diagram

```
Lead ISE (High Impedance):
     ┌─────────────────┐
     │   1MΩ Resistor  │  (Input Protection)
ISE ─┤                 ├─ Arduino A0
     │  100nF Capacitor│  (High-freq filter)
     └─────────────────┘
           │
          GND

Reference Electrode:
REF ─ Arduino A1
           │
          GND

Bluetooth Voltage Divider:
5V ──┬─ 1kΩ ──┬─ HC-05 RX
     │        │
    220Ω     GND
     │
    GND
```

---

## Component Sourcing

### Online Suppliers
- **Amazon**: Quick delivery, multiple brands
- **Aliexpress**: Budget-friendly, longer shipping
- **eBay**: Good for sensors and electrodes
- **Digikey/Mouser**: Professional components
- **Cole-Parmer**: Laboratory-grade electrodes

### Laboratory Suppliers
- **Hanna Instruments**: Lead ISE sensors and standards
- **Orion/Thermo Fisher**: Reference electrodes
- **Lab.com**: Calibration solutions

---

## Quality Assurance Checklist

- [ ] All connections soldered or properly crimped
- [ ] No loose wires or cold solder joints
- [ ] Power supply voltage verified (5V stable)
- [ ] Sensors show stable readings within ±5mV
- [ ] LCD displays characters clearly
- [ ] Bluetooth connects successfully
- [ ] Arduino communicates via serial at 9600 baud
- [ ] Battery voltage adequate (>8V for 9V battery)

---

## Troubleshooting Guide

### Issue: Arduino doesn't recognize sensors
**Solution**: 
- Verify all pin connections
- Check 1MΩ protective resistor is installed
- Test power supply with multimeter

### Issue: LCD shows gibberish
**Solution**:
- Adjust contrast potentiometer
- Verify I2C address matches in code
- Test with I2C scanner sketch

### Issue: Bluetooth won't connect
**Solution**:
- Check HC-05 voltage divider (3.3V on RX pin)
- Verify baud rate is 9600
- Reset HC-05 module with AT+RESET

### Issue: Inconsistent sensor readings
**Solution**:
- Ensure electrodes fully immersed in sample
- Wait stabilization time (1 minute minimum)
- Check for electrode drift - recalibrate

---

## 3D Printable Models

Available on repository:
- `enclosure.stl` - Main device housing
- `electrode-holder.stl` - Secure electrode mounting
- `sample-chamber.stl` - Sample container with electrode access

**Print Settings**:
- Material: PLA
- Infill: 20%
- Nozzle: 0.4mm
- Speed: 60 mm/s

---

## Safety Considerations

⚠️ **Important Safety Information**:

1. **Electrical Safety**:
   - Keep electrodes away from high voltage
   - Use proper grounding
   - Do not operate in wet environments

2. **Chemical Safety**:
   - Lead standards are toxic - handle carefully
   - Use gloves when handling calibration solutions
   - Dispose properly according to local regulations

3. **Electrode Care**:
   - Never dry store electrodes
   - Keep in storage solution when not in use
   - Handle gently - glass electrodes are fragile

4. **Battery**:
   - Store in cool, dry place
   - Do not short circuit terminals
   - Replace if shows signs of leakage

---

**Last Updated**: 2026-05-05
**Firmware Version**: 1.0
**Arduino Platform**: Arduino IDE 2.0+
