#ifndef IBUTTON_H
#define IBUTTON_H

#include <Arduino.h>

class iButton {
public:
    /**
     * @brief Конструктор класса iButton.
     * @param serial Объект Stream для использования в связи (например, Serial или SoftwareSerial).
     */
    iButton(Stream& serial);

    /**
     * @brief Инициализирует модуль iButton.
     * @return true, если инициализация прошла успешно, иначе false.
     */
    bool begin();

    /**
     * @brief Считывает ID ключа, находящегося на считывателе в данный момент.
     * @return 16-битный идентификатор ключа или 0, если ключ не найден или произошел сбой связи.
     */
    uint16_t readKey();

    /**
     * @brief Записывает новый ключ в модуль.
     * @param key 16-битный идентификатор ключа для записи.
     * @return true, если запись прошла успешно, иначе false.
     */
    bool writeKey(uint16_t key);

private:
    Stream& _serial;
    
    // Внутренние вспомогательные методы связи (если потребуется поддержка специфических протоколов)
    void sendCommand(uint8_t cmd);
    uint8_t readResponse();

};

#endif // IBUTTON_H
