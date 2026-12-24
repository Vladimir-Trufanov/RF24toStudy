/** Arduino, Esp32-C3 ****************************************** v17Power.h ***
 * 
 *              Определить напряжение питания и отправить его в очередь на сайт 
 * 
 * v1.1.1, 21.12.2026                                 Автор:      Труфанов В.Е.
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

      // Выбираем значение напряжения источника питания схемы (Вольт) 
      float Vbattf = getVbattf();
      Serial.print("vPower: "); Serial.println(Vbattf, 3);
      
      // Отмечаем завершение задачи для сторожевого таймера
      finPower = true;
      if (inumber == 3) MimicMCUhangEvent("vPower");   
      vTaskDelay(5700/portTICK_PERIOD_MS);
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
