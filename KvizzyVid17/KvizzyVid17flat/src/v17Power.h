/** Arduino, Esp32-C3 ****************************************** v17Power.h ***
 * 
 *              Определить напряжение питания и отправить его в очередь на сайт 
 * 
 * v1.2.0, 30.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 14.11.2026
**/

#pragma once            
#include <Arduino.h>
#include "v17WdtTask.h"        
#include "v17Define.h"     

// Получить значение напряжения источника питания схемы (Вольт)
float getVbattf();

bool istsoc=true;        // true - передавать температуру чипа, false - напряжение питания
uint32_t start=millis(); // начало отсчета времени для сброса сообщения

void vPower(void* pvParameters) 
{
   for ( ;; )
   {
      String jsonMess; String parm; String retMess;

      // Отмечаем начало нового цикла задачи
      oNVS.Start(namePower); 

      // Через каждые 53 секунды сообщение в очередь
      if ((millis()-start) > 53000)
      {
        if (istsoc)
        {
          // Выбираем значение напряжения источника питания схемы (Вольт) 
          float Vbattf = getVbattf();
          // Serial.print("vPower: "); Serial.println(Vbattf, 3);
          // Округляем напряжение до 2 знаков после запятой
          Vbattf=round(Vbattf * 100.0) / 100.0; 
          // Отрезаем целое в сотых долях
          int jvcc=(int)(Vbattf*100); // "333", напряжение батареи в сотых долях вольта - "Напряжение = 4.91 В"       
          // Формируем и вкладываем в очередь сообщение о напряжении питания
          // ?cycle=29825&num=8&ctrl=206&sjson={"vcc":{"power":332}} 
          jsonMess="{\"vcc\":{\"power\":"+String(jvcc)+"}}"; 
          parm="?cycle="+String(oNVS.getCikl(namePower))+"&num=8"+"&ctrl=206"+"&sjson="+jsonMess;
          //Serial.print("В очередь: "); Serial.println(parm);        
          retMess=queMessa.Send(parm);
          if (retMess!=tisOk) Serial.println(retMess); 
          vTaskDelay(50/portTICK_PERIOD_MS);
          istsoc=false;
        }
        else
        {
          // Формируем и вкладываем в очередь сообщение о температуре чипа
          // ?cycle=29824&num=9&ctrl=206&sjson={"tsoc":{"tempC":654}}
          float tempC = temperatureRead();
          // Округляем температуру до 1 знака после запятой
          tempC=round(tempC * 10.0) / 10.0; 
          // Отрезаем целое в десятых долях
          int jtempC=(int)(tempC*10); 
          jsonMess="{\"tsoc\":{\"tempC\":"+String(jtempC)+"}}"; 
          parm="?cycle="+String(oNVS.getCikl(namePower))+"&num=9"+"&ctrl=206"+"&sjson="+jsonMess;
          //Serial.print("В очередь: "); Serial.println(parm);        
          retMess=queMessa.Send(parm);
          if (retMess!=tisOk) Serial.println(retMess); 
          vTaskDelay(50/portTICK_PERIOD_MS);
          istsoc=true;
        }
        start=millis();
      }
      // Отмечаем завершение задачи для сторожевого таймера
      finPower = true;
      if (inumber == 3) MimicMCUhangEvent("vPower");   
      vTaskDelay(5300/portTICK_PERIOD_MS);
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
