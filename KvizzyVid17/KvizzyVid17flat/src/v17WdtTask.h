/** Arduino, Esp32-C3 **************************************** v17WdtTask.h ***
 * 
 *                    Определить задачи и обеспечить работу сторожевого таймера 
 * 
 * v1.0.3, 20.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 15.11.2026
**/

#pragma once            
#include <Arduino.h>
#include <ArduinoNvs.h>
#include <says.h>

static uint32_t boot_count;  // счетчик перезапусков

// Инициируем переменную начальных loop, в течение которых
// происходит инициализация системы (StateInit=10, когда система 
// проинициализирована и начались рабочие циклы)
static bool StateInit=true;

// Параметры локальной и собственной сети контроллера для передачи в html
//char hssid[12];     // не более 11 символов, латиница
////char hlocalIP[18];
//char hsoftAPIP[18];
// Данные о последней перезагрузке контроллера для передачи в html
// <tr><td class="tnet" id="dnreload"> Дата     </td><td class="tcam" id="dvreload"> 28.03.2026 </td></tr> 
// <tr><td class="tnet" id="tnreload"> Время    </td><td class="tcam" id="tvreload"> 08-36-58   </td></tr> 
// <tr><td class="tnet" id="nnreload"> Загрузка </td><td class="tcam" id="nvreload"> 12         </td></tr> 
//char nvreload[8];
//char dvreload[12];
//char tvreload[10];

// Определяем число, которое будет считываться в основном цикле
// с последовательного порта для зацикливания задач
volatile int inumber;

// Определяем задачи, их флаги для WDT, числа зацикливания задачи
/* loop(); */                    volatile bool finLoop=false;  // inumber == 1
void vBase(void* pvParameters);  volatile bool finBase=false;  // inumber == 2
void vHttps(void* pvParameters); volatile bool finHttps=false; // inumber == 3
void vPower(void* pvParameters); volatile bool finPower=false; // inumber == 4

// Определяем заголовок для объекта таймера
hw_timer_t *timer = NULL;
// Инициируем спинлок критической секции в обработчике таймерного прерывания
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

// Инициировать сторожевой таймер 
void iniWdt();                           
// Имитировать зависания задачи 
void MimicMCUhangEvent(String NameTask); 
// Изменить данные о перезагрузках контроллера 
void setReload(); 

// ***************************************************************************
// *                  Обработать прерывание сторожевого таймера              *
// ***************************************************************************
void IRAM_ATTR onTimer() 
{
  portENTER_CRITICAL_ISR(&timerMux);
  // Если еще выполняется инициализация системы, то сразу 
  // устанавливаем заново счетчик сторожевого таймера
  if (StateInit) timerWrite(timer, 0);
  else
  {
    // Если все задачи завершены хотя бы один раз (флаги завершения всех задач установлены), 
    // то сбрасываем флаги задач и снова устанавливаем счетчик сторожевого таймера
    if (finBase == true && finHttps == true && finPower == true && finLoop == true) 
    {
      // Сбрасываем флаги задач
      finBase = false;
      finHttps = false;
      finPower = false;
      finLoop = false;
      // "Пинаем собаку" - устанавливаем заново счетчик сторожевого таймера
      timerWrite(timer, 0);
    }
    // Иначе перезагружаем контроллер
    else 
    {
      Serial.println("Перезагрузка по счетчику ----------------------- !!!");
      delay(500);
      ESP.restart();
    }
  }
  portEXIT_CRITICAL_ISR(&timerMux);
}
// ***************************************************************************
// *                       Инициировать сторожевой таймер                    *
// ***************************************************************************
void iniWdt() 
{
  // Создаём объект таймера, устанавливаем его частоту отсчёта (1Mhz)
  timer = timerBegin(1000000);
  // Подключаем функцию обработчика прерывания от таймера - onTimer
  timerAttachInterrupt(timer, &onTimer);
  // Настраиваем таймер: интервал перезапуска - 20 секунд (20000000 микросекунд),
  // всегда повторяем перезапуск (третий параметр = true), неограниченное число 
  // раз (четвертый параметр = 0) 
  timerAlarm(timer, 20000000, true, 0);
}

// ***************************************************************************
// *                        Имитировать зависание задачи                     *
// ***************************************************************************
void MimicMCUhangEvent(String NameTask)
{
  while (true)
  {
    char charArray[20];  // заранее выделили буфер
    NameTask.toCharArray(charArray, sizeof(charArray));
    say("%s",charArray);
    sayln(": зависание задачи!!!");
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}
// ****************************************************************************
// *              Изменить данные о перезагрузках контроллера                 *
// ****************************************************************************
void setReload() 
{
  // После каждой перезагрузки увеличиваем счётчик загрузок и выводим в терминал.
  if (NVS.getInt("boot_count")) 
  {
    boot_count = NVS.getInt("boot_count"); 
    boot_count++;
  }
  else 
  {
    sayln("Еще нет данных о перезагрузках контроллера!");
    boot_count = 1; 
  }
  NVS.setInt("boot_count", boot_count);
  // Выбираем данные о текущем времени и дате
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  // Формируем и записываем дату
  char dvreload[12];
  strftime(dvreload, sizeof(dvreload), "%d.%m.%Y", &timeinfo);
  String datereload=String(dvreload);
  NVS.setString("datereload", datereload);
  // Формируем и записываем время
  char tvreload[10];
  strftime(tvreload, sizeof(tvreload), "%H:%M:%S", &timeinfo);
  String timereload=String(tvreload);
  NVS.setString("timereload", timereload);
  // Выбираем номер последней перезагрузки
  char nvreload[8];
  sprintf(nvreload, "%lld", NVS.getInt("boot_count")); 
  sayln("\nПоследняя перезагрузка: %s [%s, %s]",nvreload,dvreload,tvreload);
}

// *********************************************************** v17WdtTask.h ***
