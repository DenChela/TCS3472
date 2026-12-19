#include <TCS3472.h>
using namespace DenChela;

TCS3472::TCS3472():pin(255) {}

TCS3472::TCS3472(uint8_t _pin):pin(_pin) {
    pinMode(pin, INPUT_PULLUP);
}

bool TCS3472::begin() {
    return begin(100, TCS_GAIN_60X);
}

bool TCS3472::begin(uint16_t time, uint8_t gain) {
    ID = (uint8_t)TCS_getData(TCS_REG_ID, 1);
    if (ID == 255) {
        ready = false;
        return ready;
    } else ready = true;
    setTime(time);
    setGain(gain);
    TCS_send(TCS_REG_ENAMBLE, 0x01);
    if (pin == 255) {
        delay(3);
        TCS_send(TCS_REG_ENAMBLE, 0x03);
    }
    return ready;
}

void TCS3472::getColors(uint16_t *white, uint16_t *red, uint16_t *green, uint16_t *blue) {
    if (ready == false) {*white = 0xffff; *red = 0xffff; *green = 0xffff; *blue = 0xffff; return;}
    if (pin != 255) {
        uint32_t timeOut = millis();
        TCS_send(TCS_REG_ENAMBLE, 0x13);
        Wire.beginTransmission(TCS_ADRESS);
        Wire.write(0xE6);
        Wire.endTransmission();
        while (digitalRead(pin) && millis() - timeOut < MAX_TIME_COLOR) yield();
    }
    *white = TCS_getData(TCS_REG_WHITE, 2);
    *red = TCS_getData(TCS_REG_RED, 2);
    *green = TCS_getData(TCS_REG_GREEN, 2);
    *blue = TCS_getData(TCS_REG_BLUE, 2);
    if (pin != 255) TCS_send(TCS_REG_ENAMBLE, 0x01);
}

void TCS3472::setTime(uint16_t time) {
    if (ready == false) return;
    TCS_send(TCS_REG_TIME, conversionTimeToTCS(time));
}

uint16_t TCS3472::getTime() {
    if (ready == false) return 0xffff;
    return conversionTimeFromTCS(TCS_getData(TCS_REG_TIME, 1));
}

void TCS3472::setGain(uint8_t gain) {
    if (ready == false) return;
    uint8_t data = 0x03 & gain;
    TCS_send(TCS_REG_GAIN, data);
}

uint8_t TCS3472::getGain() {
    if (ready == false) return 0xff;
    return (uint8_t)TCS_getData(TCS_REG_GAIN, 1);
}

uint8_t TCS3472::getID() {
    return ID;
}

bool TCS3472::isReady() {
    return ready;
}

void TCS3472::TCS_send(uint8_t reg, uint8_t data) {
    Wire.beginTransmission(TCS_ADRESS);
    Wire.write(TCS_BIT_WRITE | reg);
    Wire.write(data);
    Wire.endTransmission();
}

uint16_t TCS3472::TCS_getData(uint8_t reg, uint8_t len) {
    Wire.beginTransmission(TCS_ADRESS);
    Wire.write(TCS_BIT_WRITE | reg);
    Wire.endTransmission();
    Wire.requestFrom(TCS_ADRESS, (int)len);
    if (len == 1) return Wire.read();
    else {
        uint16_t data = 0;
        data = Wire.read();
        data |= Wire.read() << 8;
        return data;
    }
}

uint8_t TCS3472::conversionTimeToTCS(uint16_t time) {
    if (time > 614) return 0;
    else if (time < 3) return 255;
    else return 256 - time * 10 / 24;
}

uint16_t TCS3472::conversionTimeFromTCS(uint16_t time) {
    return (256 - time) * 24 / 10;
}