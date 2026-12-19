#pragma once
#include <Arduino.h>
#include <Wire.h>

#define MAX_TIME_COLOR 5000

#define TCS_ADRESS 0x29
#define TCS_BIT_WRITE 0x80
#define TCS_REG_ENAMBLE 0x00
#define TCS_REG_TIME 0x01
#define TCS_REG_GAIN 0x0F
#define TCS_REG_ID 0x12
#define TCS_REG_WHITE 0x14
#define TCS_REG_RED 0x16
#define TCS_REG_GREEN 0x18
#define TCS_REG_BLUE 0x1A

namespace DenChela {
    class TCS3472 {
        public:
            enum TCS_gaint {
                TCS_GAIN_1X = 0,
                TCS_GAIN_4X = 1,
                TCS_GAIN_16X = 2,
                TCS_GAIN_60X = 3
            };
            //Инициализация без INT
            TCS3472();
            //Инициализация с INT
            TCS3472(uint8_t _pin);
            //Инициализация модуля со стандартными настройками
            bool begin();
            //Инициализация модуля c определёнными настройками
            bool begin(uint16_t time, uint8_t gain);
            //Получение цвета и запись в переменные по ссылке
            void getColors(uint16_t *white, uint16_t *red, uint16_t *green, uint16_t *blue);
            //Установка времени измерения цвета
            void setTime(uint16_t time);
            //Получение времени измерения
            uint16_t getTime();
            //Установка коэффициента усиления измерения цвета
            void setGain(uint8_t gain);
            //Получение коэффициента усиления измерения цвета
            uint8_t getGain();
            //Получить ID-модуля
            uint8_t getID();
            //Получить готовность модуля
            bool isReady();

        private:
            uint8_t ID = 255;                                   //ID модуля
            const uint8_t pin;                                  //Пин INT
            bool ready = false;                                 //Готовность
            //Отправка данных в модуль-TCS
            void TCS_send(uint8_t reg, uint8_t data);
            //Приём данных из модуля
            uint16_t TCS_getData(uint8_t reg, uint8_t len);
            //Конвертация времени в датчик
            uint8_t conversionTimeToTCS(uint16_t time);
            //Конвертация времени из датчика
            uint16_t conversionTimeFromTCS(uint16_t time);
    };
}
