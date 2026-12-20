/** Arduino, Esp32-C3 ****************************************** v17Power.h ***
 * 
 *              Определить напряжение питания и отправить его в очередь на сайт 
 * 
 * v1.1.0, 20.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 14.11.2026
**/

#pragma once            
#include <Arduino.h>
#include "v17WdtTask.h"        
#include "v17Define.h"        

// Получить значение напряжения источника питания схемы (Вольт)
float getVbattf();

void vPower(void* pvParameters) 
{
   for ( ;; )
   {
      // Отмечаем начало нового цикла задачи
      oNVS.Start(namePower); 
      // Выполняем задачу
      Serial.println("vPower");
      
      // Отмечаем завершение задачи для сторожевого таймера
      finPower = true;
      if (inumber == 3) MimicMCUhangEvent("vPower");   
      vTaskDelay(2700/portTICK_PERIOD_MS);
      
      /*
      // Определяем время работы цикла задачи
      uint32_t duration = xTaskGetTickCount() - start;
      // Serial.printf("Длительность vPower(): %ld ms\n", duration * portTICK_PERIOD_MS);
      // Пересчитываем усредненное и максимальное значения
      Power_duration=((Power_duration+duration)/2);
      if (duration>Pmax_duration) Pmax_duration=duration;
      // По истечении периода перезаписи значений сохраняем данные в NVS
      // и начинаем новый отсчет периода перезаписи
      uint32_t tTime=millis()-tPower;
      if (tTime>tReWriteNVS) 
      {
        tPowerSet();
        tPower=millis();
      }
      */
      // Завершаем цикл задачи
      oNVS.End(namePower); 
   }
}

// ****************************************************************************
// *        Получить значение напряжения источника питания схемы (Вольт)      *
// ****************************************************************************
float getVbattf()
{
  uint32_t Vbatt = 0;
  // Выполняем 16 считываний показаний напряжения питания (со среднего вывода делителя
  // напряжения (2 х 1MOм) и усредняем значения)  
  for(int i = 0; i < 16; i++) 
  {
    Vbatt = Vbatt + analogReadMilliVolts(A0); // ADC with correction   
  }
  // Пересчитываем значения в вольты
  float Vbattf = 2 * Vbatt / 16 / 1000.0;     // attenuation ratio 1/2, mV --> V
  return Vbattf;
}

// ************************************************************* v17Power.h ***
