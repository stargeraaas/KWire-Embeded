#include "iButton.h"

iButton::iButton(Stream& serial) : _serial(serial) {}

bool iButton::begin() {
    // Некоторым модулям может потребоваться сигнал пробуждения или специальная настройка скорости передачи данных.
    // На данный момент мы предполагаем, что порт Serial уже настроен на нужную скорость (baud rate).
    return true;
}

uint16_t iButton::readKey() {
    // Эта реализация зависит от конкретного протокола модуля RW1990/iButton.
    // Большинство модулей возвращают либо необработанный буфер, либо специфическую пару команда-ответ.
    // Пример: отправка 'R' и чтение 2 байт для получения 16-битного ключа.
    
    _serial.write('R'); // Запрос на чтение (Request Read)
    
    unsigned long startTime = millis();
    while (_serial.available() == 0 && millis() - startTime < 100); // Ожидание до 100 мс

    if (_serial.available() >= 2) {
        uint8_t high = _serial.read();
        uint8_t low = _serial.read();
        return (uint16_t)((high << 8) | low);
    }

    return 0;

}

bool iButton::writeKey(uint16_t key) {
    // Пример: отправка 'W', за которой следуют 2 байта ключа.
    _serial.write('W');
    _serial.write((uint8_t)(key >> 8));
    _serial.write((uint8_t)(key & 0xFF));

    // Ожидание подтверждения (например, 'O' или '1')
    unsigned long startTime = millis();
    while (millis() - startTime < 500) {
        if (_serial.available() > 0) {
            uint8_t response = _serial.read();
            if (response == 0x01) return true; // Предполагается, что 0x01 означает "ОК"
        }
    }

    return false;
}
