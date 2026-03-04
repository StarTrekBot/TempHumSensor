/**
 * @file TempHumSensor.h
 * @brief Library to simulate temperature and humidity sensors (GT-WT-02, Prologue-TH).
 *
 * This library simulates wireless temperature and humidity sensors using their
 * respective protocols for transmission via a digital pin.
 */

#ifndef TEMP_HUM_SENSOR_H
#define TEMP_HUM_SENSOR_H

#include <Arduino.h>

// Constants for sensor type selection
static constexpr uint8_t GT_WT_02 = 0;     ///< GT-WT-02 sensor protocol
static constexpr uint8_t PROLOGUE_TH9 = 1; ///< Prologue-TH Type 9 sensor protocol
static constexpr uint8_t PROLOGUE_TH5 = 2; ///< Prologue-TH Type 5 sensor protocol

// Limits for sensor settings
static constexpr uint8_t MAX_CHANNEL_GT_WT_02 = 3; // Channels 0-3 (0=CH1, 1=CH2, 2=CH3, 3=CH4)
static constexpr uint8_t MAX_CHANNEL_PROLOGUE = 2; // Channels 0-2 (0=CH1, 1=CH2, 2=CH3)
static constexpr float MIN_TEMP_CELSIUS = -30.0f;  // Minimum temperature in Celsius
static constexpr float MAX_TEMP_CELSIUS = 60.0f;   // Maximum temperature in Celsius
static constexpr float MIN_HUMIDITY_PERCENT = 0.0f; // Minimum humidity percentage
static constexpr float MAX_HUMIDITY_PERCENT = 99.0f; // Maximum humidity percentage

/**
 * @brief Class for simulating wireless temperature and humidity sensors.
 *
 * Supports GT-WT-02 and Prologue-TH (Type 9 and Type 5) protocols.
 */
class TempHumSensor
{
public:
    /**
     * @brief Constructor for TempHumSensor.
     * @param[in] transmitPin The digital pin used for signal transmission.
     */
    explicit TempHumSensor(uint8_t transmitPin);

    /**
     * @brief Sets the radio channel for the sensor.
     * @param[in] channel The channel number (0-3 for GT-WT-02, 0-2 for Prologue).
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void setChannel(uint8_t channel, uint8_t sensor);

    /**
     * @brief Sets the sensor ID number.
     * @param[in] id The sensor ID (value is protocol-specific).
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void setId(uint8_t id, uint8_t sensor);

    /**
     * @brief Sets the battery status.
     * @param[in] level True if battery is OK, false if low.
     */
    void setBatteryStatus(bool level);

    /**
     * @brief Sets the manual button status (forces transmission).
     * @param[in] level True if button is pressed (forces transmission), false otherwise.
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void setButtonStatus(bool level, uint8_t sensor);

    /**
     * @brief Sets the temperature value.
     * @param[in] temp Temperature in degrees Celsius.
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void setTemperature(float temp, uint8_t sensor);

    /**
     * @brief Sets the humidity value.
     * @param[in] humidity Humidity in percent.
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void setHumidity(float humidity, uint8_t sensor);

    /**
     * @brief Builds and sends a data packet with current sensor parameters.
     * @param[in] cycle Number of times to repeat the transmission.
     * @param[in] sensor The sensor type (GT_WT_02, PROLOGUE_TH9, PROLOGUE_TH5).
     */
    void buildAndSendPacket(uint8_t cycle, uint8_t sensor);

private:
    // Message buffers for each sensor protocol
    uint8_t _messageBuffer0[5]; // GT-WT-02
    uint8_t _messageBuffer1[5]; // Prologue-TH Type 9
    uint8_t _messageBuffer2[5]; // Prologue-TH Type 5

    // Protocol timing constants (microseconds) for GT-WT-02
    static const unsigned long PULSE_START_0 = 635;
    static const unsigned long PULSE_ZERO_0 = 2000;
    static const unsigned long PULSE_ONE_0 = 4030;
    static const unsigned long PULSE_SYNC_0 = 8950;

    // Protocol timing constants (microseconds) for Prologue sensors
    static const unsigned long PULSE_START_1 = 600;
    static const unsigned long PULSE_ZERO_1 = 2030;
    static const unsigned long PULSE_ONE_1 = 4100;
    static const unsigned long PULSE_SYNC_1 = 9030;

    uint8_t _transmitPin;

    // Helper functions for signal transmission
    void sendHigh();
    void sendLow();
    void sendZero(uint8_t sensor);
    void sendOne(uint8_t sensor);
    void sendQuarterMSB(uint8_t data, uint8_t sensor);
    void sendQuarterLSB(uint8_t data, uint8_t sensor);
    void sendLastByte(uint8_t data, uint8_t sensor);
    void sendData(uint8_t *data, uint8_t dataSize, uint8_t sensor);
    void sendSync(uint8_t sensor);

    // Helper functions for checksum calculation (GT-WT-02 specific)
    int calculateChecksumNibbleSum();
    void calculateAndSetChecksum();

    // CRC8 helper (if needed for other protocols in the future)
    uint8_t calculateCRC8(uint8_t *addr, uint8_t len);
};

#endif // TEMP_HUM_SENSOR_H
