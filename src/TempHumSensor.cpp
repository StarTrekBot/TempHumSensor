/**
 * @file TempHumSensor.cpp
 * @brief Implementation of the TempHumSensor library.
 */

#include "TempHumSensor.h"

TempHumSensor::TempHumSensor(uint8_t transmitPin)
    : _transmitPin(transmitPin)
{
    pinMode(_transmitPin, OUTPUT);
    digitalWrite(_transmitPin, LOW); // Ensure pin starts low
}

void TempHumSensor::sendHigh()
{
    digitalWrite(_transmitPin, HIGH);
}

void TempHumSensor::sendLow()
{
    digitalWrite(_transmitPin, LOW);
}

void TempHumSensor::sendZero(uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            sendHigh();
            delayMicroseconds(PULSE_START_0);
            sendLow();
            delayMicroseconds(PULSE_ZERO_0);
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            sendHigh();
            delayMicroseconds(PULSE_START_1);
            sendLow();
            delayMicroseconds(PULSE_ZERO_1);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::sendOne(uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            sendHigh();
            delayMicroseconds(PULSE_START_0);
            sendLow();
            delayMicroseconds(PULSE_ONE_0);
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            sendHigh();
            delayMicroseconds(PULSE_START_1);
            sendLow();
            delayMicroseconds(PULSE_ONE_1);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::sendSync(uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            sendHigh();
            delayMicroseconds(PULSE_START_0);
            sendLow();
            delayMicroseconds(PULSE_SYNC_0);
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            sendHigh();
            delayMicroseconds(PULSE_START_1);
            sendLow();
            delayMicroseconds(PULSE_SYNC_1);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::sendQuarterMSB(uint8_t data, uint8_t sensor)
{
    sendBit(bitRead(data, 7), sensor);
    sendBit(bitRead(data, 6), sensor);
    sendBit(bitRead(data, 5), sensor);
    sendBit(bitRead(data, 4), sensor);
}

void TempHumSensor::sendQuarterLSB(uint8_t data, uint8_t sensor)
{
    sendBit(bitRead(data, 3), sensor);
    sendBit(bitRead(data, 2), sensor);
    sendBit(bitRead(data, 1), sensor);
    sendBit(bitRead(data, 0), sensor);
}

void TempHumSensor::sendBit(bool bit, uint8_t sensor)
{
    if (bit) {
        sendOne(sensor);
    } else {
        sendZero(sensor);
    }
}

void TempHumSensor::sendLastByte(uint8_t data, uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            sendBit(bitRead(data, 7), sensor);
            sendBit(bitRead(data, 6), sensor);
            sendBit(bitRead(data, 5), sensor);
            sendBit(bitRead(data, 4), sensor);
            sendBit(bitRead(data, 3), sensor);
            sendSync(sensor);
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            sendBit(bitRead(data, 7), sensor);
            sendBit(bitRead(data, 6), sensor);
            sendBit(bitRead(data, 5), sensor);
            sendBit(bitRead(data, 4), sensor);
            // Prologue protocol specifics: often sends a '1' bit here
            sendOne(sensor);
            sendSync(sensor);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::sendData(uint8_t *data, uint8_t dataSize, uint8_t sensor)
{
    for (uint8_t i = 0; i < dataSize; ++i) {
        if (i < dataSize - 1) {
            sendQuarterMSB(data[i], sensor);
            sendQuarterLSB(data[i], sensor);
        } else {
            sendLastByte(data[i], sensor);
        }
    }
}

void TempHumSensor::buildAndSendPacket(uint8_t cycle, uint8_t sensor)
{
    // Calculate checksum for GT-WT-02 only before sending
    if (sensor == GT_WT_02) {
        calculateAndSetChecksum();
    }

    uint8_t *buffer;
    switch (sensor) {
        case GT_WT_02:
            buffer = _messageBuffer0;
            break;
        case PROLOGUE_TH9:
            buffer = _messageBuffer1;
            break;
        case PROLOGUE_TH5:
            buffer = _messageBuffer2;
            break;
        default:
            return; // Invalid sensor type
    }

    for (uint8_t i = 0; i < cycle; ++i) {
        sendData(buffer, 5, sensor); // All buffers are size 5
    }
}

void TempHumSensor::setId(uint8_t id, uint8_t sensor)
{
    uint8_t tmp;
    switch (sensor) {
        case GT_WT_02:
            _messageBuffer0[0] = id;
            break;
        case PROLOGUE_TH9:
            _messageBuffer1[0] = 0x90 | ((id >> 4) & 0x0F); // Type 9 + high nibble of ID
            _messageBuffer1[1] = (id << 4) & 0xF0;          // Low nibble of ID
            break;
        case PROLOGUE_TH5:
            _messageBuffer2[0] = 0x50 | ((id >> 4) & 0x0F); // Type 5 + high nibble of ID
            _messageBuffer2[1] = (id << 4) & 0xF0;          // Low nibble of ID
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::setBatteryStatus(bool level)
{
    // Update battery bit for all protocols
    if (level) { // Battery OK
        _messageBuffer0[1] &= 0x7F; // Clear bit 7 (GT-WT-02)
        _messageBuffer1[1] |= 0x08; // Set bit 3 (Prologue)
        _messageBuffer2[1] |= 0x08; // Set bit 3 (Prologue)
    } else { // Battery Low
        _messageBuffer0[1] |= 0x80; // Set bit 7 (GT-WT-02)
        _messageBuffer1[1] &= 0xF7; // Clear bit 3 (Prologue)
        _messageBuffer2[1] &= 0xF7; // Clear bit 3 (Prologue)
    }
}

void TempHumSensor::setButtonStatus(bool level, uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            if (level) {
                _messageBuffer0[1] |= 0x40; // Set bit 6
            } else {
                _messageBuffer0[1] &= 0xBF; // Clear bit 6
            }
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            if (level) {
                _messageBuffer1[1] |= 0x04; // Set bit 2 (Prologue TH9)
                _messageBuffer2[1] |= 0x04; // Set bit 2 (Prologue TH5)
            } else {
                _messageBuffer1[1] &= 0xFB; // Clear bit 2 (Prologue TH9)
                _messageBuffer2[1] &= 0xFB; // Clear bit 2 (Prologue TH5)
            }
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::setChannel(uint8_t channel, uint8_t sensor)
{
    switch (sensor) {
        case GT_WT_02:
            if (channel > MAX_CHANNEL_GT_WT_02) channel = MAX_CHANNEL_GT_WT_02;
            _messageBuffer0[1] = (_messageBuffer0[1] & 0xCF) | ((channel & 0x03) << 4);
            break;
        case PROLOGUE_TH9:
        case PROLOGUE_TH5:
            if (channel > MAX_CHANNEL_PROLOGUE) channel = MAX_CHANNEL_PROLOGUE;
            _messageBuffer1[1] = (_messageBuffer1[1] & 0xFC) | (channel & 0x03);
            _messageBuffer2[1] = (_messageBuffer2[1] & 0xFC) | (channel & 0x03);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::setTemperature(float temp, uint8_t sensor)
{
    // Clamp temperature to valid range
    if (temp > MAX_TEMP_CELSIUS) temp = MAX_TEMP_CELSIUS;
    if (temp < MIN_TEMP_CELSIUS) temp = MIN_TEMP_CELSIUS;

    int16_t tempInt = static_cast<int16_t>(temp * 10); // Scale by 10

    switch (sensor) {
        case GT_WT_02:
            _messageBuffer0[1] = (_messageBuffer0[1] & 0xF0) | ((tempInt >> 8) & 0x0F);
            _messageBuffer0[2] = tempInt & 0xFF;
            break;
        case PROLOGUE_TH9:
            _messageBuffer1[2] = (tempInt >> 4) & 0xFF;
            _messageBuffer1[3] = (_messageBuffer1[3] & 0xF0) | ((tempInt << 4) & 0xF0);
            break;
        case PROLOGUE_TH5:
            _messageBuffer2[2] = (tempInt >> 4) & 0xFF;
            _messageBuffer2[3] = (_messageBuffer2[3] & 0xF0) | ((tempInt << 4) & 0xF0);
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

void TempHumSensor::setHumidity(float humidity, uint8_t sensor)
{
    // Clamp humidity to valid range and convert to integer
    if (humidity > MAX_HUMIDITY_PERCENT) humidity = MAX_HUMIDITY_PERCENT;
    if (humidity < MIN_HUMIDITY_PERCENT) humidity = MIN_HUMIDITY_PERCENT;
    uint8_t hum = static_cast<uint8_t>(humidity + 0.5f); // Round to nearest integer

    switch (sensor) {
        case GT_WT_02:
            _messageBuffer0[3] = (_messageBuffer0[3] & 0x01) | ((hum << 1) & 0xFE);
            break;
        case PROLOGUE_TH9:
            _messageBuffer1[3] = (_messageBuffer1[3] & 0xF0) | ((hum >> 4) & 0x0F);
            _messageBuffer1[4] = (hum << 4) & 0xF0;
            break;
        case PROLOGUE_TH5:
            _messageBuffer2[3] = (_messageBuffer2[3] & 0xF0) | ((hum >> 4) & 0x0F);
            _messageBuffer2[4] = (hum << 4) & 0xF0;
            break;
        default:
            // Invalid sensor type, do nothing
            break;
    }
}

int TempHumSensor::calculateChecksumNibbleSum()
{
    // Only applies to GT-WT-02 protocol
    int sum = 0;
    for (int i = 0; i < 4; i++) { // Sum nibbles of first 4 bytes
        sum += (_messageBuffer0[i] >> 4) & 0x0F;
        sum += _messageBuffer0[i] & 0x0F;
    }
    // Sum high nibble of 5th byte (only part of it is data)
    sum += (_messageBuffer0[4] >> 4) & 0x0F;
    return sum;
}

void TempHumSensor::calculateAndSetChecksum()
{
    // Only applies to GT-WT-02 protocol
    int sum_nibbles = calculateChecksumNibbleSum();
    int checksum = sum_nibbles & 0x3F; // Modulo 64

    _messageBuffer0[3] = (_messageBuffer0[3] & 0xE1) | ((checksum & 0x1C) >> 2);
    _messageBuffer0[4] = (checksum & 0x03) << 6;
}

uint8_t TempHumSensor::calculateCRC8(uint8_t *addr, uint8_t len)
{
    // Placeholder implementation - implement specific CRC8 algorithm if needed
    // This is a common polynomial, adjust based on protocol requirements
    uint8_t crc = 0x00;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= addr[i];
        for (uint8_t j = 0; j < 8; j++) {
            if ((crc & 0x80) != 0) {
                crc = (uint8_t)((crc << 1) ^ 0x31);
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}
