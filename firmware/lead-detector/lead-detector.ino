/*
 * LEAD DETECTOR - Main Firmware
 * Portable Electrochemical Lead Water Detection Device
 * 
 * Detects lead concentration in drinking water (0-50 μg/L)
 * Uses potentiometric electrochemistry with lead-selective electrode (ISE)
 * 
 * Hardware: Arduino Uno/Nano + Lead ISE + Reference Electrode + LCD + Bluetooth
 * Author: Lead Detector Project
 * Version: 1.0
 * Date: 2026-05-05
 */

#include <Wire.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
#include "config.h"

// Initialize LCD (RS, EN, D4, D5, D6, D7)
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

// Initialize Bluetooth Serial (RX, TX)
SoftwareSerial btSerial(BT_RX, BT_TX);

// ===== GLOBAL VARIABLES =====
float calibration_voltage_1 = 0.0;
float calibration_voltage_2 = 0.0;
float calibration_point_1 = CAL_POINT_1;
float calibration_point_2 = CAL_POINT_2;
boolean is_calibrated = false;
unsigned long last_measurement_time = 0;
unsigned long last_display_update = 0;
float last_lead_concentration = 0.0;
float last_measured_voltage = 0.0;
int measurement_count = 0;

// ===== SETUP =====
void setup() {
  // Initialize Serial (USB debugging)
  Serial.begin(9600);
  
  // Initialize Bluetooth Serial
  btSerial.begin(BT_BAUD_RATE);
  
  // Initialize LCD
  lcd.begin(LCD_COLS, LCD_ROWS);
  
  // Initialize pins
  pinMode(SENSOR_PIN, INPUT);
  pinMode(REFERENCE_PIN, INPUT);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(BATTERY_VOLTAGE_PIN, INPUT);
  
  // Initial LED blink
  digitalWrite(STATUS_LED, HIGH);
  delay(500);
  digitalWrite(STATUS_LED, LOW);
  delay(500);
  
  // Welcome message
  Serial.println("\n=== LEAD DETECTOR STARTING ===");
  Serial.println("Version 1.0");
  Serial.println("Build: Arduino Uno/Nano");
  Serial.println("");
  
  lcd.print("LEAD DETECTOR");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
  
  Serial.println("Sensor initialized");
  Serial.println("System Ready!");
  Serial.println("");
  printCommands();
}

// ===== MAIN LOOP =====
void loop() {
  // Check for serial commands (USB)
  if (Serial.available() > 0) {
    char command = Serial.read();
    processCommand(command);
  }
  
  // Check for Bluetooth commands
  if (btSerial.available() > 0) {
    char btCommand = btSerial.read();
    processBTCommand(btCommand);
  }
  
  // Update display periodically
  if (millis() - last_display_update > DISPLAY_REFRESH_RATE) {
    updateDisplay();
    last_display_update = millis();
  }
  
  // Check battery voltage
  checkBattery();
}

// ===== COMMAND PROCESSING =====
void processCommand(char cmd) {
  switch(cmd) {
    case 'M':
    case 'm':
      startMeasurement();
      break;
      
    case 'C':
    case 'c':
      startCalibration();
      break;
      
    case 'D':
    case 'd':
      showDiagnostics();
      break;
      
    case 'S':
    case 's':
      showSensorData();
      break;
      
    case 'H':
    case 'h':
      printCommands();
      break;
      
    case '\n':
    case '\r':
      // Ignore newlines
      break;
      
    default:
      Serial.println("Unknown command. Type 'H' for help.");
  }
}

void processBTCommand(char cmd) {
  // Bluetooth commands similar to serial
  processCommand(cmd);
  
  // Also send JSON response for app
  if (cmd == 'M' || cmd == 'm') {
    sendBTData();
  }
}

// ===== MEASUREMENT FUNCTION =====
void startMeasurement() {
  Serial.println("\n>>> Starting Measurement <<<");
  
  if (!is_calibrated) {
    Serial.println("ERROR: Device not calibrated!");
    Serial.println("Please run calibration first (type 'C')");
    lcd.clear();
    lcd.print("NOT CALIBRATED");
    lcd.setCursor(0, 1);
    lcd.print("Run calib. first");
    return;
  }
  
  lcd.clear();
  lcd.print("Measuring...");
  lcd.setCursor(0, 1);
  lcd.print("Stabilizing");
  
  // Stabilization delay
  delay(STABILIZATION_TIME);
  
  // Read sensor voltage
  float voltage = readAveragedVoltage(NUM_SAMPLES);
  last_measured_voltage = voltage;
  
  // Convert voltage to lead concentration using calibration curve
  float lead_concentration = voltageToLeadConcentration(voltage);
  last_lead_concentration = lead_concentration;
  
  // Ensure result within range
  if (lead_concentration < LEAD_RANGE_MIN) {
    lead_concentration = LEAD_RANGE_MIN;
  }
  if (lead_concentration > LEAD_RANGE_MAX) {
    lead_concentration = LEAD_RANGE_MAX;
  }
  
  // Print results to serial
  Serial.println("\n=== MEASUREMENT RESULT ===");
  Serial.print("Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" mV");
  Serial.print("Lead Concentration: ");
  Serial.print(lead_concentration, 2);
  Serial.println(" μg/L");
  
  // Determine status
  String status = getStatus(lead_concentration);
  Serial.print("Status: ");
  Serial.println(status);
  Serial.println("");
  
  // Update LCD
  lcd.clear();
  lcd.print("Pb: ");
  lcd.print(lead_concentration, 2);
  lcd.print(" ug/L");
  lcd.setCursor(0, 1);
  lcd.print(status);
  
  // LED feedback
  if (lead_concentration > WARNING_THRESHOLD) {
    blinkLED(100, 5); // Fast blink = warning
  } else {
    blinkLED(500, 2); // Slow blink = ok
  }
  
  // Send to Bluetooth
  sendBTMeasurement(lead_concentration, voltage, status);
  
  measurement_count++;
  last_measurement_time = millis();
}

// ===== CALIBRATION FUNCTION =====
void startCalibration() {
  Serial.println("\n>>> Starting Calibration <<<");
  Serial.println("Point 1: Insert 1.0 μg/L standard");
  Serial.println("Press 'ENTER' when ready...");
  
  lcd.clear();
  lcd.print("Point 1:");
  lcd.setCursor(0, 1);
  lcd.print("Insert 1ug/L std");
  
  // Wait for user input
  waitForUserInput();
  
  // Read calibration point 1
  Serial.println("Reading point 1...");
  lcd.clear();
  lcd.print("Reading");
  lcd.setCursor(0, 1);
  lcd.print("Std 1");
  
  delay(2000); // Stabilize
  calibration_voltage_1 = readAveragedVoltage(NUM_SAMPLES);
  
  Serial.print("Calibration Voltage 1: ");
  Serial.print(calibration_voltage_1, 2);
  Serial.println(" mV");
  
  Serial.println("\nPoint 2: Insert 10.0 μg/L standard");
  Serial.println("Press 'ENTER' when ready...");
  
  lcd.clear();
  lcd.print("Point 2:");
  lcd.setCursor(0, 1);
  lcd.print("Insert 10ug/L std");
  
  waitForUserInput();
  
  // Read calibration point 2
  Serial.println("Reading point 2...");
  lcd.clear();
  lcd.print("Reading");
  lcd.setCursor(0, 1);
  lcd.print("Std 2");
  
  delay(2000); // Stabilize
  calibration_voltage_2 = readAveragedVoltage(NUM_SAMPLES);
  
  Serial.print("Calibration Voltage 2: ");
  Serial.print(calibration_voltage_2, 2);
  Serial.println(" mV");
  
  // Validate calibration
  float voltage_diff = abs(calibration_voltage_1 - calibration_voltage_2);
  if (voltage_diff < 5.0) {
    Serial.println("ERROR: Calibration voltages too close!");
    Serial.println("Electrodes may not be responding properly.");
    lcd.clear();
    lcd.print("CALIBRATION");
    lcd.setCursor(0, 1);
    lcd.print("FAILED");
    is_calibrated = false;
    return;
  }
  
  // Mark as calibrated
  is_calibrated = true;
  
  Serial.println("\n=== CALIBRATION COMPLETE ===");
  lcd.clear();
  lcd.print("CALIBRATED!");
  lcd.setCursor(0, 1);
  lcd.print("Ready to measure");
  
  blinkLED(200, 5);
  
  delay(2000);
}

// ===== SENSOR READING FUNCTION =====
float readAveragedVoltage(int samples) {
  float sum = 0.0;
  
  for (int i = 0; i < samples; i++) {
    // Read sensor and reference voltages
    int sensorRaw = analogRead(SENSOR_PIN);
    int refRaw = analogRead(REFERENCE_PIN);
    
    // Convert to voltage (0-5V)
    float sensorVoltage = (sensorRaw / (float)ADC_RESOLUTION) * ADC_VOLTAGE * 1000; // in mV
    float refVoltage = (refRaw / (float)ADC_RESOLUTION) * ADC_VOLTAGE * 1000;       // in mV
    
    // Calculate difference (sensor - reference)
    float differentialVoltage = sensorVoltage - refVoltage;
    
    sum += differentialVoltage;
    delay(10); // Small delay between samples
  }
  
  return sum / samples;
}

// ===== VOLTAGE TO CONCENTRATION CONVERSION =====
float voltageToLeadConcentration(float voltage) {
  // Using two-point calibration with linear interpolation
  // Nernst equation: E = E0 + (nRT/nF) * ln([Pb2+])
  // For linear response: Voltage = slope * log10([Pb2+]) + intercept
  
  float voltage_diff = calibration_voltage_2 - calibration_voltage_1;
  float concentration_diff = log10(calibration_point_2) - log10(calibration_point_1);
  
  if (concentration_diff == 0) {
    return calibration_point_1; // Avoid division by zero
  }
  
  float slope = voltage_diff / concentration_diff;
  float intercept = calibration_voltage_1 - slope * log10(calibration_point_1);
  
  // Solve for concentration: log10([Pb2+]) = (Voltage - intercept) / slope
  float log_concentration = (voltage - intercept) / slope;
  float concentration = pow(10, log_concentration);
  
  return concentration;
}

// ===== STATUS DETERMINATION =====
String getStatus(float concentration) {
  if (concentration < EPA_ACTION_LEVEL) {
    return "OK - Safe";
  } else if (concentration < CRITICAL_THRESHOLD) {
    return "WARNING!";
  } else {
    return "CRITICAL!!!";
  }
}

// ===== DIAGNOSTICS =====
void showDiagnostics() {
  Serial.println("\n=== SYSTEM DIAGNOSTICS ===");
  Serial.print("Calibrated: ");
  Serial.println(is_calibrated ? "YES" : "NO");
  
  if (is_calibrated) {
    Serial.print("Calibration Point 1: ");
    Serial.print(calibration_voltage_1, 2);
    Serial.println(" mV");
    Serial.print("Calibration Point 2: ");
    Serial.print(calibration_voltage_2, 2);
    Serial.println(" mV");
  }
  
  Serial.print("Last Voltage: ");
  Serial.print(last_measured_voltage, 2);
  Serial.println(" mV");
  Serial.print("Last Concentration: ");
  Serial.print(last_lead_concentration, 2);
  Serial.println(" μg/L");
  Serial.print("Measurements Count: ");
  Serial.println(measurement_count);
  
  float battery = readBatteryVoltage();
  Serial.print("Battery Voltage: ");
  Serial.print(battery, 2);
  Serial.println(" V");
  
  Serial.println("");
}

// ===== SENSOR DATA =====
void showSensorData() {
  Serial.println("\n=== SENSOR DATA ===");
  
  for (int i = 0; i < 5; i++) {
    float voltage = readAveragedVoltage(50);
    Serial.print("Sample ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(voltage, 2);
    Serial.println(" mV");
    delay(500);
  }
  
  Serial.println("");
}

// ===== LCD DISPLAY UPDATE =====
void updateDisplay() {
  // Show last measurement or waiting screen
  if (last_measurement_time > 0 && (millis() - last_measurement_time) < 10000) {
    // Show recent measurement
    lcd.clear();
    lcd.print("Pb:");
    lcd.print(last_lead_concentration, 1);
    lcd.print("ug/L");
    lcd.setCursor(0, 1);
    lcd.print(getStatus(last_lead_concentration));
  } else {
    // Show waiting screen
    lcd.clear();
    lcd.print("Ready");
    lcd.setCursor(0, 1);
    lcd.print("Type 'M' measure");
  }
}

// ===== BLUETOOTH DATA TRANSMISSION =====
void sendBTMeasurement(float concentration, float voltage, String status) {
  // Send JSON formatted data
  String jsonData = "{";
  jsonData += "\"pb_ug_l\":" + String(concentration, 2) + ",";
  jsonData += "\"voltage_mv\":" + String(voltage, 2) + ",";
  jsonData += "\"status\":\"" + status + "\",";
  jsonData += "\"timestamp\":" + String(millis());
  jsonData += "}";
  
  btSerial.println(jsonData);
}

void sendBTData() {
  if (is_calibrated) {
    sendBTMeasurement(last_lead_concentration, last_measured_voltage, 
                      getStatus(last_lead_concentration));
  } else {
    btSerial.println("{\"error\":\"Device not calibrated\"}");
  }
}

// ===== BATTERY MONITORING =====
float readBatteryVoltage() {
  int rawValue = analogRead(BATTERY_VOLTAGE_PIN);
  // Convert to voltage (assuming voltage divider: 10k-10k = 1:1)
  float voltage = (rawValue / (float)ADC_RESOLUTION) * ADC_VOLTAGE * 2;
  return voltage;
}

void checkBattery() {
  static unsigned long lastBatteryCheck = 0;
  
  if (millis() - lastBatteryCheck > 60000) { // Check every minute
    float batteryVoltage = readBatteryVoltage();
    
    if (batteryVoltage < LOW_BATTERY_THRESHOLD) {
      Serial.println("WARNING: Low battery voltage!");
      blinkLED(50, 10);
    }
    
    lastBatteryCheck = millis();
  }
}

// ===== UTILITY FUNCTIONS =====
void waitForUserInput() {
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) {
    Serial.read();
  }
}

void blinkLED(int delayMs, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(STATUS_LED, HIGH);
    delay(delayMs);
    digitalWrite(STATUS_LED, LOW);
    delay(delayMs);
  }
}

void printCommands() {
  Serial.println("\n=== AVAILABLE COMMANDS ===");
  Serial.println("  'M' - Start Measurement");
  Serial.println("  'C' - Start Calibration");
  Serial.println("  'D' - Show Diagnostics");
  Serial.println("  'S' - Show Sensor Data");
  Serial.println("  'H' - Show Help");
  Serial.println("============================\n");
}

// END OF FIRMWARE
