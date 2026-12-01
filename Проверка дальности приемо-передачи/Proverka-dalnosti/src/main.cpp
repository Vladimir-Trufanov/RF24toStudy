// * PlatformIO Esp32-8266 ****************************** Proverka-dalnosti ***
// *                                                                          *
// *              Проверить дальность обмена между NRF24L01 и NRF24L01+PA+LNA *
// *                                                                          *
// * v1.1.0, 01.12.2026                            Автор:       Труфанов В.Е. *
// * Copyright © 2026 tve                          Дата создания:  29.11.2026 *
// ****************************************************************************

#include <Arduino.h>
#include <ESP8266WiFi.h>

#define LED_BUILTIN2 2

#include <SPI.h>      
#include <nRF24L01.h> 
#include <RF24.h>     

// Для ESP07
RF24 radio(5,15);         // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

// Устанавливаем адрес "трубы" - адрес передатчика и явно указываем компилятору, 
// что литерал имеет тип unsigned long (как минимум 32 бита) 
// для предотвращения неявного усечения значения
const uint32_t pipeIn = (uint32_t)0x7878787878; 

#include <espnow.h>
/*
[7]   ESP32-2432S028 (CYD)         MAC-Address: B8:D6:1A:5C:F9:54
                    Formated: {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54} 

[13]  13_ESP32_2432S028_CYD        MAC_ADDRESS: A4:F0:0F:5A:B5:54   
    uint8_t  MAC_FORMATED[] = {0xA4, 0xF0, 0x0F, 0x5A, 0xB5, 0x54};
*/

uint8_t receiverAddress[] = {0xB8, 0xD6, 0x1A, 0x5C, 0xF9, 0x54};

void blink(); 
void ViewInfo();


void messageSent(uint8_t *macAddr, uint8_t status) 
{
  Serial.print("Send status: ");
  if(status == 0)
  {
    Serial.println("Success");
  }
  else
  {
    Serial.println("Error");
  }
}

void setup() 
{
  Serial.begin(115200);
  delay(3000);
  ViewInfo(); 
  pinMode(LED_BUILTIN2, OUTPUT);
  digitalWrite(LED_BUILTIN2, HIGH); 
  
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
  
  delay(5000);
  Serial.println("Начало прослушивания");      
  radio.begin();                    // инициировали работу nRF24L01
  radio.setChannel(0x6f);           // установили канал
  radio.openReadingPipe(0, pipeIn); // открыли "трубу" чтения
  radio.startListening();           // начали прослушивать
  Serial.println("");
}

void loop() 
{
  // delay(5000);
  // blink();
  // Если модуль получил информацию, считываем буфер до 32 символов
  if (radio.available()) 
  { 
    char text[34] = {0};             // переменная, хранящая текст сообщения
    yield(); 
    radio.read(&text, sizeof(text)); // считали текст сообщения
    yield(); 
    
    esp_now_send(receiverAddress, (uint8_t *) text, sizeof(text)-1); // -1 to not send the NULL terminator
    Serial.println(text);            // вывели текст в монитор порта
  }
  // Прерываем блокировку процессора ESP8266 (ESP32)
  // (на мгновение передаём управление фоновым функциям Wi-Fi и предотвращаем перезагрузку
  // от сторожевого таймера)
  yield(); 
}

void blink() 
{
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(100);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
  delay(100);                      
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(100);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
  delay(100);                      
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(100);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
}

void ViewInfo() 
{
  Serial.println("\nESP8266 Parameters:");
  Serial.println("-------------------");
  
  // Информация о чипе
  Serial.print("Chip ID:     ");
  Serial.println(ESP.getChipId());
  
  // MAC-адрес
  Serial.print("MAC-Address: ");
  String mac = WiFi.macAddress();
  Serial.println(mac);

  Serial.print("Formated:    ");
  Serial.print("{");
  int index = 0;
  for(int i=0; i<6; i++)
  {
    Serial.print("0x");
    Serial.print(mac.substring(index, index+2));
    if(i<5)
    {
      Serial.print(", ");
    }
    index += 3;
  }
  Serial.println("}");

  // Реальный размер флеш-памяти
  uint32_t realSize = ESP.getFlashChipRealSize();
  Serial.printf("Размер флеш-памяти: %u байт\n", realSize);
  Serial.println("-------------------");
}

// ****************************************************** Proverka-dalnosti ***
