/*
 * Configuration File - Lead Detector
 * All configurable parameters for the lead detection device
 */

#ifndef CONFIG_H
#define CONFIG_H

// ===== PIN CONFIGURATION =====
#define SENSOR_PIN A0              // Analog pin for lead ISE sensor
#define REFERENCE_PIN A1           // Analog pin for reference electrode
#define LCD_RS 12
#define LCD_EN 11
#define LCD_D4 5
#define LCD_D5 4
#define LCD_D6 3
#define LCD_D7 2
#define BT_RX 0                    // Serial RX (connect to HC-05 TX)
#define BT_TX 1                    // Serial TX (connect to HC-05 RX)
#define STATUS_LED 13              // LED for status indication

// ===== SENSOR CONFIGURATION =====
#define NUM_SAMPLES 100            // Number of samples to average
#define ADC_RESOLUTION 1024        // 10-bit ADC
#define ADC_VOLTAGE 5.0            // Reference voltage (5V for Arduino)
#define SENSOR_CALIBRATION_OFFSET 0.0  // Calibration offset in mV

// ===== LEAD DETECTION PARAMETERS =====
#define LEAD_RANGE_MIN 0.0         // Minimum lead concentration (μg/L)
#define LEAD_RANGE_MAX 50.0        // Maximum lead concentration (μg/L)
#define EPA_ACTION_LEVEL 15.0      // EPA action level (μg/L)

// ===== NERNST EQUATION PARAMETERS =====
#define NERNST_SLOPE 29.15         // mV per decade (at 25°C for divalent ions)
#define TEMPERATURE 25.0           // Operating temperature (°C)
#define FARADAY_CONSTANT 96485.3   // C/mol

// ===== CALIBRATION STANDARDS =====
#define CAL_POINT_1 1.0            // First calibration point (μg/L)
#define CAL_POINT_2 10.0           // Second calibration point (μg/L)
#define CAL_POINT_3 50.0           // Third calibration point (μg/L)

// ===== MEASUREMENT PARAMETERS =====
#define MEASUREMENT_DELAY 2000     // Delay between measurements (ms)
#define STABILIZATION_TIME 1000    // Time to stabilize electrode (ms)
#define SAMPLE_VOLUME 15           // Sample volume in mL

// ===== DISPLAY CONFIGURATION =====
#define LCD_COLS 16
#define LCD_ROWS 2
#define DISPLAY_REFRESH_RATE 500   // ms between display updates

// ===== BLUETOOTH CONFIGURATION =====
#define BT_BAUD_RATE 9600          // HC-05 default baud rate
#define BT_TIMEOUT 5000            // ms before BT connection timeout

// ===== DATA LOGGING =====
#define LOG_MEASUREMENTS true      // Enable measurement logging
#define LOG_FREQUENCY 100          // Log every N measurements
#define MAX_LOG_ENTRIES 1000       // Maximum stored entries

// ===== ALERT THRESHOLDS =====
#define WARNING_THRESHOLD 15       // Warning if exceeds EPA level
#define CRITICAL_THRESHOLD 30      // Critical alert threshold

// ===== SYSTEM PARAMETERS =====
#define BATTERY_VOLTAGE_PIN A2     // Battery voltage monitoring
#define LOW_BATTERY_THRESHOLD 3.5  // Volts - alert if below this
#define AUTO_SHUTDOWN_TIME 600000  // 10 minutes - ms before auto-shutdown

#endif // CONFIG_H
