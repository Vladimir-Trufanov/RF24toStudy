/** ESP32-Esp8266-Arduino                                *** with_DHT1122.h ***
 * 
 * Обеспечить работу с датчиками температуры и влажности DHT11-DHT22
 * 
 * v1.1.0, 23.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 29.10.2026
**/

#pragma once

#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

// Настраиваем статичные параметры класса
// ----------------------------------------------------------------------------
DHT_Unified dht11x(3, DHT11);
DHT_Unified dht22x(9, DHT22);
// ----------------------------------------------------------------------------

class Tdhtx
{
  public:

  Tdhtx(); 
  // Снять показание влажности
  float getHumi(DHT_Unified dht, bool isSerial=false);  
  // Снять показание температуры
  float getTemp(DHT_Unified dht,bool isSerial=false); 

  private:

  sensors_event_t event;  // событие показания датчика
};
  
Tdhtx::Tdhtx() 
{
  // Инициализируем датчики
  dht11x.begin();
  dht22x.begin();
};

float Tdhtx::getHumi(DHT_Unified dht, bool isSerial) 
{
  float Humi=-1;
  dht.humidity().getEvent(&event);
  Humi=event.relative_humidity; 
  if (isnan(Humi)) 
  {
    // в случае проблем с датчиком влажности выводим следующий текст
    Serial.println("Ошибка считывания влажности!");
  }
  else 
  {
    // При необходимости трассируем считанное значение
    if (isSerial)
    {
      //Serial.print("Влажность:    "); Serial.print(Humi); Serial.println(" %");
    }
  }
  return Humi;
};
// ****************************************************************************
// *                          Снять показание температуры                     *
// ****************************************************************************
float Tdhtx::getTemp(DHT_Unified dht,bool isSerial) 
{ 
  float TempC=-111;
  dht.temperature().getEvent(&event);
  TempC=event.temperature; 
  if (isnan(TempC)) 
  {
    // в случае проблем с датчиком температуры выводим следующий текст
    Serial.println("Ошибка считывания температуры!");
  }
  else 
  {
    // При необходимости трассируем считанное значение
    if (isSerial)
    {
      //Serial.print("Температура:  "); Serial.print(TempC); Serial.println(" °C");
    }
  }
  return TempC;
}

// ********************************************************* with_DHT1122.h ***

