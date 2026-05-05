/*
 * Sensor Interface Header - Lead Detector
 * Handles ISE sensor initialization and voltage reading
 */

#ifndef SENSOR_H
#define SENSOR_H

#include "config.h"

class LeadSensor {
  private:
    float readBuffer[NUM_SAMPLES];
    int bufferIndex;
    float lastVoltage;
    unsigned long lastReadTime;
    
  public:
    LeadSensor();
    
    // Initialize sensor pins and parameters
    void init();
    
    // Read raw ADC value and convert to voltage
    float readVoltage();
    
    // Read and average multiple samples
    float readAveragedVoltage(int samples = NUM_SAMPLES);
    
    // Get last read voltage
    float getLastVoltage();
    
    // Get reference electrode voltage
    float getReferenceVoltage();
    
    // Detect if electrode is connected properly
    boolean isConnected();
    
    // Get sensor diagnostics
    void printDiagnostics();
};

#endif // SENSOR_H
