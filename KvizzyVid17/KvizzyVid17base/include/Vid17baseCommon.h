/** ESP32-Esp8266-Arduino                             *** Vid17baseCommon.h ***
 * 
 * Выделенные общие функции нижнего уровня
 * 
 * v1.2.2, 29.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 02.11.2026
**/

#pragma once

#include <Arduino.h>
#include <RF24.h>                 // подключили библиотеку RF24
#include <iarduino_VCC.h>         // http://iarduino.ru
#include <with_DHT1122.h>

// Подключаем объект для чтения с датчика температуры и влажности
Tdhtx dht;

// Готовим возможность моделирования значений температуры и влажности
bool isDebug = false;   // true - режим отладки 

// Определяем число, которое будет считываться в основном цикле
// для включения-выключения моделирования

// Включить моделирование значений температуры и влажности        - inumber == 11
// ВЫКЛЮЧИТЬ моделирование значений температуры и влажности       - inumber == 2
volatile int inumber;
int valtemp=0; int valhumi=0;   // cмоделированные значение температуры и влажности 

// Преобразовать беззнаковое  целое в строку символов
char* IntToChar(uint32_t numbIn); 
// Сформировать и отправить json-сообщение по температуре и влажности
void makeHumiTemp(RF24 radio); 
// Сформировать и отправить сообщения по уровню воды и напряжению питания 
void makeWater(RF24 radio); 
void makePower(RF24 radio); 

// Смоделировать значение температуры 
int setTemp()
{
  valtemp++;
  if (valtemp>990) valtemp=0; 
  return valtemp;
}
// Смоделировать значение влажности 
int setHumi()
{
  valhumi++;
  if (valhumi>99) valhumi=0; 
  return valhumi;
}

// ****************************************************************************
// *            Преобразовать беззнаковое  целое в строку символов            *
// ****************************************************************************
char charNumby[10]; // char[9]+'\0'
char* IntToChar(uint32_t numbIn) 
{
  uint32_t numby=numbIn;
  memset(charNumby,'\0',10); 
  if (numby>999999999) numby=999999999;
  String(numby).toCharArray(charNumby,10);
  return charNumby;
}
// ****************************************************************************
// *    Сформировать и отправить json-сообщение по температуре и влажности    *
// ****************************************************************************
void _makeHumiTemp(RF24 radio, uint8_t dhtype) 
{
  // Резервируем буфер сообщения на 31 символ + завершающий ноль
  char text[32] = "Hello МиР! -------------- 31";  // текст сообщения = 32 символа
  //Serial.println(text);  

  // Выбираем влажность и округляем до целого
  int jhumi; // "46", процент влажности - "Влажность = 46%"   
  if (isDebug) jhumi=setHumi();
  else 
  {
    float humi;
    if (dhtype == DHT11) humi = dht.getHumi(dht11x,true); 
    else humi = dht.getHumi(dht22x,true); 
    humi = round(humi);
    // Отрезаем целое
    jhumi=(int)humi;  
  }
  // Выбираем температуру и округляем до десятых долей
  int jtempC; // "248", температура в десятых градусах цельсия - "Температура = 24.8°C"       
  if (isDebug) jtempC=setTemp();
  else 
  {
    float tempC;
    if (dhtype == DHT11) tempC = dht.getTemp(dht11x,true); 
    else tempC = dht.getTemp(dht22x,true); 
    tempC = round(tempC*10.0)/10.0;
    // Отрезаем целое десятых долей 
    jtempC=(int)(tempC*10);      
  }
  // Чистим строку сообщения
  memset(text,'\0',32); 
  // Формируем прообраз json-сообщения с показаниями температуры и влажности - "dht22":{"humi":46,"tempC":248}     
  if (dhtype == DHT11) strcat(text,"\"dht11\":{\"humi\":"); 
  else strcat(text,"\"dht22\":{\"humi\":"); 
  strcat(text,IntToChar(jhumi));   
  strcat(text,",\"tempC\":"); 
  strcat(text,IntToChar(jtempC));   
  strcat(text,"}");   
  // Отсылаем сообщение
  radio.write(&text, sizeof(text));  
  Serial.println(text); // вывели текст в монитор порта
}

void makeHumiTemp(RF24 radio) 
{
  _makeHumiTemp(radio, DHT11); 
  delay(50); 
  _makeHumiTemp(radio, DHT22); 
}
// ****************************************************************************
// *  Сформировать и отправить сообщения по уровню воды и напряжению питания  *
// ****************************************************************************
int Pin_pwr=4;  // назначили вывод подачи питания к датчику
int loopWater()  
{
  digitalWrite(Pin_pwr, HIGH); // включили датчик
  delay(50);                   // прогрели датчик 50 миллисекунд
  // Считываем и усредняем 5 показаний
  long sum = 0;
  for (int i = 0; i < 5; i++) 
  { 
    sum += analogRead(A0);
    delay(10);
  }
  int water = sum/5;  
  digitalWrite(Pin_pwr, LOW); // выключили датчик
  delay(50);
  return water;
}
void makeWater(RF24 radio) 
{
  // Резервируем буфер сообщения на 31 символ + завершающий ноль
  char text[32] = "Hello МиР! -------------- 31";  // текст сообщения = 32 символа
  //Serial.println(text);  
  // Считываем уровень воды в интервале от 0 до 1023
  // int water = analogRead(A0);  
  int water = loopWater();  
  //Serial.print("Уровень воды:   "); Serial.print(water); Serial.println(" ед");
  // Чистим строку сообщения
  memset(text,'\0',32); 
  // String s_WATER = "{\"water\":{\"level\":"+String(water)+"}}"; Serial.print(s_WATER+"\n ");  
  // Формируем прообраз json-сообщения с показанием уровня воды - "water":{"level":697}     
  strcat(text,"\"water\":{\"level\":"); 
  strcat(text,IntToChar(water));   
  strcat(text,"}");   
  // Отсылаем сообщение
  radio.write(&text, sizeof(text));  
  Serial.println(text); // вывели текст в монитор порта
}
// ****************************************************************************
// *       Сформировать и отправить сообщения по напряжению питания           *
// ****************************************************************************
void makePower(RF24 radio) 
{
  // Резервируем буфер сообщения на 31 символ + завершающий ноль
  char text[32] = "Hello МиР! -------------- 31";  // текст сообщения = 32 символа
  //Serial.println(text);  

  // Снимаем напряжение батареи
  delay(1000);
  float Vcc=analogRead_VCC();
  //Serial.print("Напряжение:     "); Serial.print(Vcc); Serial.println(" В");
  // Округляем напряжение до 2 знаков после запятой
  Vcc=round(Vcc * 100.0) / 100.0; 
  // Отрезаем целое в сотых долях
  int jvcc=(int)(Vcc*100); // "491", напряжение батареи в сотых долях вольта - "Напряжение = 4.91 В"       
  // Чистим строку сообщения
  memset(text,'\0',32); 
  // String s_POWER = "{\"vcc\":{\"power\":"+String(jvcc)+"}}"; Serial.print(s_POWER+"\n ");  
  // Формируем прообраз json-сообщения с показанием уровня воды - "water":{"level":697}     
  strcat(text,"\"vcc\":{\"power\":"); 
  strcat(text,IntToChar(jvcc));   
  strcat(text,"}");   
  // Отсылаем сообщение
  radio.write(&text, sizeof(text)); 
  Serial.println(text); // вывели текст в монитор порта
}

// ****************************************************** Vid17baseCommon.h ***

