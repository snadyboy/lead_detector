# Getting Started Guide - Lead Detector

## Complete Setup Instructions (5-6 hours)

---

## 📋 Prerequisites

**Knowledge Required**:
- Basic electronics (voltage, current, ohms)
- Arduino programming basics
- Serial communication basics

**Tools Needed**:
- Multimeter
- Soldering iron (optional, depending on assembly)
- Screwdrivers (Phillips, flathead)
- Wire strippers
- Small pliers

**Time Estimate**: 5-6 hours total

---

## Phase 1: Hardware Assembly (1-2 hours)

### 1.1 Gather Components
- [ ] Order all components from BOM.md
- [ ] Verify all parts received
- [ ] Test Arduino and Bluetooth modules individually

### 1.2 Breadboard Setup
```
Step 1: Organize Breadboard
- Place Arduino Uno on left side
- Reserve right side for sensor circuits
- Connect power rails (5V and GND)

Step 2: Power Distribution
- 9V Battery (+) → through on/off switch → Arduino VIN
- 9V Battery (-) → Arduino GND
- Connect GND rail across entire breadboard
```

### 1.3 Sensor Connections

**Lead ISE Sensor**:
```
ISE BNC Connector:
  Inner pin → 1MΩ Resistor → Arduino A0
  Outer shield → GND

Protective Circuit:
  Arduino A0 ──┬─ 100nF Cap ─ GND
               │
             (prevent noise)
```

**Reference Electrode**:
```
Reference ─ Arduino A1
     │
    GND
```

### 1.4 LCD Display Connection (16x2)
```
Pin Connections:
LCD Pin 1 (GND) → GND
LCD Pin 2 (5V) → 5V
LCD Pin 4 (RS) → Arduino Pin 12
LCD Pin 6 (EN) → Arduino Pin 11
LCD Pin 11 (D4) → Arduino Pin 5
LCD Pin 12 (D5) → Arduino Pin 4
LCD Pin 13 (D6) → Arduino Pin 3
LCD Pin 14 (D7) → Arduino Pin 2

Contrast Adjustment:
- Connect 10kΩ potentiometer between 5V, GND, and LCD Pin 3
- This lets you adjust display contrast
```

### 1.5 Bluetooth Module (HC-05)
```
⚠️ IMPORTANT: HC-05 operates at 3.3V, not 5V!

Use Voltage Divider for RX pin:
5V ──┬─ 1kΩ Resistor ──┬─ HC-05 RX (pin 1)
     │                 │
    220Ω Resistor      100nF Cap
     │                 │
    GND              GND

Direct Connections:
HC-05 TX (pin 2) → Arduino Pin 10
HC-05 VCC (pin 4) → 5V (with 1000μF capacitor to GND)
HC-05 GND (pin 3) → GND

Breadboard Layout:
┌─────────────────────────┐
│ HC-05 Module            │
│ 1:RX (via divider)      │
│ 2:TX → Pin 10           │
│ 3:GND                   │
│ 4:VCC (5V)              │
└─────────────────────────┘
```

### 1.6 Status LED
```
Arduino Pin 13 ──┬─ 220Ω Resistor ──┬─ LED (+)
                 │                  │
                GND               LED (-) → GND
```

### 1.7 Verify Connections
```
Checklist:
- [ ] All power connections tight
- [ ] No loose wires
- [ ] Sensor protected with 1MΩ resistor
- [ ] Bluetooth voltage divider installed
- [ ] LCD contrast pot in place
- [ ] All GND connections unified
- [ ] 5V stable on multimeter
```

---

## Phase 2: Firmware Installation (30 minutes)

### 2.1 Install Arduino IDE
1. Download from **https://www.arduino.cc/en/software**
2. Install for your operating system
3. Launch Arduino IDE

### 2.2 Clone Repository
```bash
git clone https://github.com/snadyboy/lead_detector.git
cd lead_detector/firmware/lead-detector
```

### 2.3 Open Sketch
1. Open `lead-detector.ino` in Arduino IDE
2. All supporting files (.cpp, .h) will auto-load

### 2.4 Install Libraries
In Arduino IDE, go to **Sketch → Include Library → Manage Libraries**:

Search and install:
- [ ] LiquidCrystal (for 16x2 LCD)
- [ ] SoftwareSerial (should be built-in)

### 2.5 Configure Board
1. **Tools → Board → Arduino Uno**
2. **Tools → Port → Select your COM port**
3. **Tools → Programmer → AVRISP mkII**

### 2.6 Upload Firmware
1. Connect Arduino via USB
2. Click **Upload** button (or Ctrl+U)
3. Wait for "Done uploading" message

```
Expected Output:
Sketch uses 8,234 bytes (25%) of program storage space
Global variables use 423 bytes (20%) of dynamic memory
```

### 2.7 Verify Upload
1. Open **Tools → Serial Monitor**
2. Set baud rate to **9600**
3. You should see:
```
=== LEAD DETECTOR STARTING ===
Version 1.0
Build: Arduino Uno/Nano

Sensor initialized
System Ready!

Commands:
  'M' - Start Measurement
  'C' - Start Calibration
  'D' - Show Diagnostics
  'S' - Show Sensor Data
=======================
```

---

## Phase 3: Calibration (1-2 hours)

### 3.1 Prepare Standards
You need TWO lead reference standards:
- **Standard 1**: 1.0 μg/L
- **Standard 2**: 10.0 μg/L

**Where to buy**:
- Hanna Instruments
- Cole-Parmer
- LabChem

### 3.2 Prepare Electrodes
1. Remove electrodes from storage solution
2. Rinse gently with distilled water
3. Dab dry with lens paper (not cotton)
4. Allow 2-3 minutes to equilibrate

### 3.3 Insert First Standard
```
Step-by-step:
1. Pour ~20 mL of 1.0 μg/L standard into sample chamber
2. Insert lead ISE and reference electrode
3. Wait 1 minute for stabilization
4. Keep electrodes immersed
```

### 3.4 Start Calibration
In Serial Monitor, type **`C`** and press Enter

```
System will ask:
"Point 1: Insert 1.0 μg/L standard
Press 'ENTER' when ready..."

Response: Press ENTER

LCD will show:
"Reading
Std 1"

Wait for measurement to complete...
```

After completion, you'll see:
```
Calibration Point 1: XXX.X mV
(Display and Serial show result)
```

### 3.5 Insert Second Standard
1. Remove electrodes from first standard
2. Rinse with distilled water
3. Pour ~20 mL of 10.0 μg/L standard
4. Insert electrodes again

### 3.6 Complete Calibration
In Serial Monitor, press ENTER again

```
System will process:
"Point 2: Insert 10.0 μg/L standard
Press 'ENTER' when ready..."

Wait for final measurement...

You'll see:
"=== CALIBRATION COMPLETE ==="
```

### 3.7 Verify Calibration
```
In Serial Monitor:
- Type 'D' for diagnostics
- Look for "Calibrated: YES"
- Check both calibration voltages displayed

Expected Output:
Calibration Voltages:
  Point 1: -150.5 mV
  Point 2: -89.3 mV
```

---

## Phase 4: First Test Measurement (15 minutes)

### 4.1 Prepare Test Sample
1. Collect water sample to test
2. Allow to reach room temperature (20-25°C)
3. Filter if visibly turbid

### 4.2 Start Measurement
```
In Serial Monitor:
Type 'M' and press ENTER

LCD shows:
"Measuring
Stabilizing..."

Wait 2-3 minutes for electrode stabilization
```

### 4.3 Review Results
After measurement completes:

```
Serial Monitor shows:
Measured Voltage: -120.5 mV
Lead Concentration: 3.45 μg/L
Status: OK - Safe

LCD displays:
"Pb: 3.45 ug/L
 OK - Safe"
```

### 4.4 Validate Result
- If result is reasonable for your sample
- Repeat 2-3 times to verify consistency
- Results should agree within ±5%

**Expected Results**:
- Tap water: 0-5 μg/L (safe)
- Contaminated: 15-50 μg/L (warning)
- Highly contaminated: >50 μg/L (critical)

---

## Phase 5: Mobile App Integration (30 minutes)

### 5.1 Pair Bluetooth
On your Android phone:
1. **Settings → Bluetooth → ON**
2. Scan for devices
3. Look for **"HC-05"**
4. Connect (PIN: 1234 typically)

### 5.2 Download App
- [ ] Download mobile app from repository
- [ ] Or build from source code in `mobile-app/`

### 5.3 Configure Bluetooth in App
1. Open Lead Detector app
2. Tap "Bluetooth Settings"
3. Select "HC-05"
4. App will connect

### 5.4 Test Data Transmission
```
In App:
1. Tap "Start Measurement"
2. Device measures lead
3. Results appear in app
4. Data saved to device

Expected App Display:
Lead: 3.45 μg/L
Status: SAFE
Voltage: -120.5 mV
Timestamp: 2026-05-05 14:32:00
```

### 5.5 Export Data
- [ ] Generate PDF report
- [ ] Export to CSV
- [ ] Save to cloud (optional)

---

## Phase 6: Testing & Validation (1-2 hours)

### 6.1 Accuracy Test
Test against known samples:

```
Test Protocol:
1. Prepare 5 samples (0, 5, 10, 25, 50 μg/L)
2. Measure each 3 times
3. Record all results
4. Calculate average for each sample
5. Compare to expected values

Acceptable Accuracy: ±15% error
```

### 6.2 Precision Test
```
Same sample, multiple measurements:
1. Measure same sample 10 times
2. Record all values
3. Calculate standard deviation
4. SD should be <5% of mean

Example:
Measurement 1: 10.2 μg/L
Measurement 2: 10.1 μg/L
Measurement 3: 10.3 μg/L
...
Average: 10.2 μg/L
SD: 0.1 μg/L (acceptable)
```

### 6.3 Battery Test
```
1. Fully charge 9V battery
2. Perform measurements until battery depletes
3. Record number of measurements
4. Should get 40-60 measurements per charge
```

### 6.4 Long-term Storage Test
```
1. Store electrodes in storage solution
2. Test after 1 week, 1 month
3. Recalibrate if drift detected
4. Document electrode lifespan
```

---

## 🎉 Congratulations!

Your Lead Detector is now fully operational!

### Next Steps:
- [ ] Test tap water in your home
- [ ] Test multiple water sources
- [ ] Document results
- [ ] Share findings
- [ ] Consider improvements

### Common Issues & Solutions

| Issue | Cause | Solution |
|-------|-------|----------|
| LCD shows gibberish | Wrong I2C address | Run I2C scanner sketch |
| No Bluetooth connection | Wrong baud rate | Check HC-05 configuration |
| Inconsistent readings | Electrode drift | Recalibrate |
| High readings (>50 μg/L) | Contaminated electrodes | Clean with distilled water |
| Battery drains quickly | Sleep mode not working | Check power consumption |

---

## Maintenance Schedule

```
Daily Use:
- Rinse electrodes after each measurement
- Store in storage solution

Weekly:
- Deep clean electrodes with distilled water
- Check battery voltage
- Verify calibration stability

Monthly:
- Recalibrate if drift detected
- Replace battery if needed
- Check all connections

Quarterly:
- Replace electrode if response time increases
- Update firmware if new version available
- Review and document all measurements
```

---

## Support Resources

- **Documentation**: See `/docs` folder
- **Troubleshooting**: `/docs/troubleshooting.md`
- **Theory**: `/docs/theory.md`
- **FAQ**: `/docs/faq.md`
- **Safety**: `/docs/safety.md`

---

**Congratulations on building your Lead Detector! 🎊**

**Questions?** Check the repository issues or create a discussion.

**Last Updated**: 2026-05-05
