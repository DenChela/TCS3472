/* Пример с INT: каждый вызов getColors() запускает новый цикл измерения с нуля
(рестарт через AEN) и ждёт аппаратного прерывания о его завершении.
Окно интеграции получается детерминированным — подходит для импульсного света
(вспышка включается непосредственно перед вызовом getColors()). */

#include <TCS3472.h>
using namespace DenChela;

TCS3472 tcs(2);    // INT подключён к GPIO2 (через диод на питание — см. README)

void setup() {
    Wire.begin();
    Serial.begin(76800);
    Serial.println();
    if (tcs.begin(100, TCS3472::TCS_GAIN_4X) == false) {
        Serial.println(F("Модуль не найден"));
        while (true) delay(1000);
    }
}

void loop() {
    // Между вызовами датчик спит (AEN = 0) — энергопотребление минимально.
    uint32_t t = micros();
    uint16_t color[4];
    tcs.getColors(&color[0], &color[1], &color[2], &color[3]);
    t = micros() - t;
    Serial.print(F("Белый => ")); Serial.print(color[0]);
    Serial.print(F(", красный => ")); Serial.print(color[1]);
    Serial.print(F(", зелёный => ")); Serial.print(color[2]);
    Serial.print(F(", синий => ")); Serial.print(color[3]);
    Serial.print(F(", время измерения => ")); Serial.println(t);
    delay(1000);
}
