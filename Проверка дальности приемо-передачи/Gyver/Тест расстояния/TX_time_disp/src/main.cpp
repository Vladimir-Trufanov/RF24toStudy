// *********************************************************** TX_time_disp ***
// *                                                                          *
// *        По количеству принимаемых сообщений определить дальность передачи *
// *                     данных между NRF24L01 и NRF24L01+PA+LNA - передатчик *
// *                                                                          *
// * v2.0.0, 04.12.2026                            Автор:       Труфанов В.Е. *
// * Copyright © 2026 tve                          Дата создания:  04.12.2026 *
// ****************************************************************************

#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"
#include "with_nRF24L01.h"

// Для Arduino UNO
RF24 radio(6,7);          // указали номера выводов nRF24L01: CE и CSN
// Для ESP07
// RF24 radio(5,15);      // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

// Устанавливаем адрес "трубы" 
// const uint32_t pipe = (uint32_t)0x7878787878; 
byte pipe[6] = {"truba"}; 

void setup() 
{
  Serial.begin(115200);               // открыли порт для связи с ПК

  radio.begin();                      // активировали модуль
  radio.setAutoAck(0);                // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);            // (время между попыткой достучаться, число попыток)
  radio.setPayloadSize(32);           // размер пакета, в байтах
  radio.openWritingPipe(pipe);        // открыли канал для передачи данных (считаем что 0 канал)
  radio.setChannel(0x6f);             // установили номер канала (в котором нет шумов!)

  radio.setPALevel (RF24_PA_MAX);     // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS);   // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  // должна быть одинакова на приёмнике и передатчике!
  // при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();        // начали работу
  radio.stopListening();  // не слушаем радиоэфир, мы передатчик
}

void loop(void) 
{
  // Отсылаем сообщение в 32 символа
  const char text[] = "Hello МИР! -------------- 31"; 
  radio.write(&text, sizeof(text));  // отослали текст
  //Serial.println(text);            // вывели текст в монитор порта
  delay(5);
}


/*
Оригинальная версия от Alex Gyver

#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"

// Для Arduino UNO
RF24 radio(6,7);          // указали номера выводов nRF24L01: CE и CSN
// Для ESP07
// RF24 radio(5,15);      // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

byte address[][6] = {"1Node", "2Node", "3Node", "4Node", "5Node", "6Node"}; //возможные номера труб

byte counter = 1;

void setup() 
{
  Serial.begin(115200);               // открываем порт для связи с ПК

  radio.begin();                      // активировать модуль
  radio.setAutoAck(0);                // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);            // (время между попыткой достучаться, число попыток)

  radio.setPayloadSize(32);           // размер пакета, в байтах

  radio.openWritingPipe(address[0]);  // мы - труба 0, открываем канал для передачи данных
  radio.setChannel(0x60);             // выбираем канал (в котором нет шумов!)

  radio.setPALevel (RF24_PA_MIN);     // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS);   // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  // должна быть одинакова на приёмнике и передатчике!
  // при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();        // начать работу
  radio.stopListening();  // не слушаем радиоэфир, мы передатчик
}

void loop(void) 
{
  radio.write(&counter, 1);
  delay(5);
}
*/

// *********************************************************** TX_time_disp ***
