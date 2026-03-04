/*
 * Simple example for TempHumSensor library
 * Demonstrates basic usage of GT-WT-02 sensor simulation
 */

#include "TempHumSensor.h"

// Create instance of TempHumSensor class
// Connect your transmitter module to pin 4
TempHumSensor sensor(4);

void setup() {
  Serial.begin(115200);
  
  // Set sensor parameters
  sensor.setChannel(0, GT_WT_02);      // Channel 1
  sensor.setId(1, GT_WT_02);          // Sensor ID 1
  sensor.setBatteryStatus(true);      // Battery OK
  sensor.setTemperature(22.5, GT_WT_02); // 22.5°C
  sensor.setHumidity(47.0, GT_WT_02);    // 47% humidity
  
  Serial.println("GT-WT-02 sensor simulation started");
}

void loop() {
  // Send data packet (repeat 10 times for reliability)
  sensor.buildAndSendPacket(10, GT_WT_02);
  
  Serial.println("Data packet sent");
  
  // Wait before next transmission
  delay(30000); // 30 seconds between transmissions
}
