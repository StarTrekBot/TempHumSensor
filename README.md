# TempHumSensor Library

This Arduino library simulates wireless temperature and humidity sensors using their respective protocols for transmission via a digital pin.

## Supported Sensors
- GT-WT-02
- Prologue-TH Type 9
- Prologue-TH Type 5

## Installation
1. Download the library as a ZIP file
2. In Arduino IDE, go to Sketch > Include Library > Add .ZIP Library
3. Select the downloaded ZIP file

## Usage
Connect your 433MHz transmitter module to a digital pin and use the library as shown in the example.

## Example
See `examples/SimpleExample/SimpleExample.ino` for basic usage.

## API Reference
- `TempHumSensor(uint8_t transmitPin)` - Constructor
- `setChannel(uint8_t channel, uint8_t sensor)` - Set radio channel
- `setId(uint8_t id, uint8_t sensor)` - Set sensor ID
- `setBatteryStatus(bool level)` - Set battery status
- `setButtonStatus(bool level, uint8_t sensor)` - Set button status
- `setTemperature(float temp, uint8_t sensor)` - Set temperature
- `setHumidity(float humidity, uint8_t sensor)` - Set humidity
- `buildAndSendPacket(uint8_t cycle, uint8_t sensor)` - Send data packet

## Constants
- `GT_WT_02`, `PROLOGUE_TH9`, `PROLOGUE_TH5` - Sensor types
- Various limits and ranges defined in header file
