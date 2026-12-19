/* Базовый пример: чтение цвета без использования INT.
Датчик работает непрерывно, getColors() возвращает последнее завершённое измерение. */

#include <TCS3472.h>
using namespace DenChela;

TCS3472 tcs;    // без INT

void setup() {
    Wire.begin();
    Serial.begin(76800);
    Serial.println();
    if (tcs.begin(100, TCS3472::TCS_GAIN_4X) == false) {
        Serial.println(F("Модуль не найден"));
        while (true) delay(1000);
    }

    /* Первый замер после begin() ещё не завершён —
    первые вызовы getColors() могут вернуть данные прошлого цикла. */
    delay(100);
}

void loop() {
    uint16_t color[4];
    tcs.getColors(&color[0], &color[1], &color[2], &color[3]);
    Serial.print(F("Белый => ")); Serial.print(color[0]);
    Serial.print(F(", красный => ")); Serial.print(color[1]);
    Serial.print(F(", зелёный => ")); Serial.print(color[2]);
    Serial.print(F(", синий => ")); Serial.println(color[3]);
    delay(1000);
}
