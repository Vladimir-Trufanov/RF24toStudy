// *********************************************************** RX_time_disp ***
// *                                                                          *
// *        По количеству принимаемых сообщений определить дальность передачи *
// *                       данных между NRF24L01 и NRF24L01+PA+LNA - приемник *
// *                                                                          *
// * v2.0.0, 04.12.2026                            Автор:       Труфанов В.Е. *
// * Copyright © 2026 tve                          Дата создания:  04.12.2026 *
// ****************************************************************************

#include <ESP8266WiFi.h>
#include <espnow.h>
/*
[7]   ESP32-2432S028 (CYD)         MAC-Address: B8:D6:1A:5C:F9:54
                    Formated: {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54} 

[13]  13_ESP32_2432S028_CYD        MAC_ADDRESS: A4:F0:0F:5A:B5:54   
    uint8_t  MAC_FORMATED[] = {0xA4, 0xF0, 0x0F, 0x5A, 0xB5, 0x54};
*/
uint8_t receiverAddress[] = {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54};

#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"

// Для Arduino UNO
// RF24 radio(6,7);       // указали номера выводов nRF24L01: CE и CSN
// Для ESP07
RF24 radio(5,15);         // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

// Устанавливаем адрес "трубы" 
// const uint32_t pipe = (uint32_t)0x7878787878; 
byte pipe[6] = {"truba"}; 

byte pipeNo, gotByte;

void messageSent(uint8_t *macAddr, uint8_t status) 
{
  /*
  Serial.print("ESP_NOW ");
  if(status == 0)
  {
    Serial.println("отправлен");
  }
  else
  {
    Serial.println("не доставлен");
  }
  */
}

void setup() 
{
  Serial.begin(115200);
  // Инициализируем ESPNow
  /*
  Возвращаемое значение esp_now_init() показывает, завершился ли процесс без ошибок.
  Аналогичным образом мы используем возвращаемое значение esp_now_add_peer(). 
  Важно: функция не проверяет, действительно ли узел доступен. Но, например, 
  вы получите сообщение об ошибке, если превышено максимальное количество узлов.

  С помощью esp_now_register_send_cb((esp_now_send_cb_t)messageSent); мы 
  регистрируем функцию messageSent, которая вызывается после отправки сообщения. 
  Параметры предопределены.

  Проверка status в функции messageSent и проверка result в качестве возвращаемого значения
  esp_now_send() проверяют разные критерии.
  */
  WiFi.mode(WIFI_STA);
  if (esp_now_init() == 0) 
  {
    Serial.println("ESPNow проинициализировано");
  }
  else 
  {
    Serial.println("Неудача инициализации ESPNow");
    return;
  }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  // Добавляем устройство в список сопряжённыз для протокола ESP-NOW
  // до отправки данных на это устройство. Без добавления в список 
  // система не позволит отправить данные на указанный MAC-адрес.
  // Отправка готовится по 0 (текущему) каналу без шифрования (NULL,0) 
  uint8_t result = esp_now_add_peer(receiverAddress, ESP_NOW_ROLE_CONTROLLER, 0, NULL, 0);
  if(result != 0)
  {
    Serial.println("Failed to add peer");
  }
  // Регистрируем callback-функцию, которая будет вызываться каждый раз после того, 
  // как данные успешно отправлены с одного устройства ESP-NOW на другое.
  esp_now_register_send_cb(messageSent);  
  yield(); 

  radio.begin();                    // активировали модуль
  radio.setAutoAck(0);              // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);          // (время между попыткой достучаться, число попыток)
  radio.setPayloadSize(32);         // размер пакета, в байтах

  radio.openReadingPipe(0, pipe);   // хотим слушать трубу 0
  radio.setChannel(0x6f);           // выбрали канал (в котором нет шумов!)

  radio.setPALevel (RF24_PA_MAX);   // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS); // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  // должна быть одинакова на приёмнике и передатчике!
  // при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();                  // начали работу
  radio.startListening();           // начинаем слушать эфир, мы приёмный модуль
}

#define timeoutDLT 10000            // интервал для вывода последнего переданного сообщения 
volatile uint32_t timeDLT = millis();

void loop()
{
  int count = 0;
  char text[34] = {0};                 // переменная, хранящая текст сообщения
  volatile long timer = millis();
  while (millis() - timer < 2000) 
  {
    while (radio.available(&pipeNo)) 
    { 
      // Считаем, сколько раз услышали эфир
      count++;
      yield(); 
      radio.read(&text, sizeof(text)); // считали текст сообщения
      yield(); 
    
      // esp_now_send(receiverAddress, (uint8_t *) text, sizeof(text)-1); // -1 to not send the NULL terminator
      // Serial.println(text);         // вывели текст в монитор порта
      // yield();
    }
    yield();
  }

  // Выводим насчитанное число
  Serial.println(count);
  // Отсылаем число
  char charArray[8];                   // буфер числа должен быть достаточно большим
  ultoa(count,charArray,10);           // 10 — основание (десятичная система)
  esp_now_send(receiverAddress, (uint8_t *) charArray, sizeof(charArray)-1); // -1 to not send the NULL terminator
 
  if ((millis()-timeDLT)>timeoutDLT)
  {
    Serial.println(text);
    esp_now_send(receiverAddress, (uint8_t *) text, sizeof(text)-1); // -1 to not send the NULL terminator
    timeDLT = millis();
    yield();
  }
}

/*
Оригинальная версия от Alex Gyver

#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"

// Для Arduino UNO
// RF24 radio(6,7);       // указали номера выводов nRF24L01: CE и CSN
// Для ESP07
RF24 radio(5,15);         // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

byte address[][6] = {"1Node", "2Node", "3Node", "4Node", "5Node", "6Node"}; //возможные номера труб
byte pipeNo, gotByte;

void setup() 
{
  Serial.begin(115200);
  
  radio.begin();            // активировать модуль
  radio.setAutoAck(0);      // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);  // (время между попыткой достучаться, число попыток)

  radio.setPayloadSize(32); // размер пакета, в байтах

  radio.openReadingPipe(1, address[0]); // хотим слушать трубу 0
  radio.setChannel(0x60);   // выбираем канал (в котором нет шумов!)

  radio.setPALevel (RF24_PA_MIN);     // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS);   // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  // должна быть одинакова на приёмнике и передатчике!
  // при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();        // начать работу
  radio.startListening(); // начинаем слушать эфир, мы приёмный модуль
}

void loop()
{
  int count = 0;
  volatile long timer = millis();
  while (millis() - timer < 2000) 
  {
    while ( radio.available(&pipeNo)) 
    { // слушаем эфир со всех труб
      radio.read( &gotByte, 1 );         // чиатем входящий сигнал
      count++;
      yield();
    }
    yield();
  }
  Serial.println(count);
  String nums = String(round(count));
 }
 */
