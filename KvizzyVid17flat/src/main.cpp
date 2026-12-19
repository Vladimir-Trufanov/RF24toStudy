// ******************************************************** KvizzyVid17flat ***
// *                                                                          *
// *            Принимать json-сообщения о показаниях температуры, влажности, *
// *      уровня воды, напряжения питания с нижнего уровня (из подвала дома), *
// *         снимать значение напряжения на промежуточном уровне и передавать *
// *        по Internet WiFi на сайт (выполнять работу промежуточного уровня) * 
// *                                                                          *
char v17ver[]="v 1.3.3, 19.12.2026";
// *                                               Автор:       Труфанов В.Е. *
// * Copyright © 2026 tve                          Дата создания:  19.10.2026 *
// ****************************************************************************

#include <Arduino.h>
#include <ArduinoNvs.h>

#include <WiFi.h>
#include "v17WiFi.h"
//#include <says.h>
#include <ResetReason.h>

// ============================================== 1. Инициировать использование очереди ===
// Подключаем файлы обеспечения передачи и приёма сообщений через очередь                //
#include "QueChar.h"     // заголовочный файл класса TQueMessage                         //
// Назначаем объект работы с сообщениями через очередь                                   //
TQue queMessa;                                                                           //
// ========================================================================================                                                                                         

#include "v17Define.h"
#include "v17Trass.h"

// Определяем задачи и готовим работу сторожевого таймера 
#include "v17WdtTask.h"        
// Подключаем задачи
#include "v17Base.h"     // 7-3307 принять сообщение нижнего уровня и отправить его в очередь на сайт
#include "v17Https.h"    // 6-5000 отправить сообщение из очереди на сайт
#include "v17Power.h"    // 5-3511 определить напряжение питания и отправить его в очередь на сайт

// Определяем объект для синхронизации времени 
#include "AttachSNTP.h"
TAttachSNTP oSNTP;

/*
// Определяем задачи и объект хранения переменных задач в NVS 
#include "TaskNVS.h"

char nameLoop[10]  = "loop";    // фоновая основная задача  
char nameBase[10]  = "vBase";   // приём сообщений по радио с нижнего уровня   
char nameHttps[10] = "vHttps";  // отправка сообщений из очереди на сайт    

STaskNVS taski[3] = 
{
  {"loop",   0, 0, 0, 0},
  {"vBase",  0, 0, 0, 0},
  {"vHttps", 0, 0, 0, 0},
};
TTaskNVS oNVS(taski,2);
*/

void setup() 
{
  Serial.begin(115200);
  Serial.print("\n");
  // Инициируем сторожевой таймер 
  NVS.begin();
  iniWdt(); 
  // Инициализируем ESP_NOW (TEsparTools/says.h)
  ini_Esp_Now(); 
  sayln(v17ver);
  // Выбираем сохраненные данные в NVS
  tBaseInit(); 
  tPowerInit();
  // Назначаем контакт A0 на приём показаний напряжения питания
  // и получаем первое значение напряжения источника питания схемы (Вольт) 
  pinMode(A0, INPUT); 
  float Vbattf = getVbattf();
  sayln("VCC = %4.2f", Vbattf);

  oNVS.Init(nameLoop); 
  oNVS.Init(nameBase); 
  oNVS.printReadings(); 
} 

void loop() 
{
  // Отмечаем начало нового цикла 
  iLoop++;
  oNVS.Start(nameLoop); 

  uint32_t tTime=millis();
  // Считываем с последовательного порта целое число
  // (так как в зависимости от окружения за целым числом может следовать нулевое значение,
  // то отсекаем 0)
  if (Serial.available() > 0) 
  {
    int ii=Serial.parseInt();
    if (ii>0) inumber=ii;
    vTaskDelay(100/portTICK_PERIOD_MS);
  }
  // Отрабатываем инициализацию системы
  if (StateInit)
  {
    // Публикуем причину предыдущего сброса
    PrintResetReason();
    // Выполняем подключение к WiFi-сети
    WiFi_connect(); 
    // Синхронизируем время с интервалом по умолчанию 60 мин
    oSNTP.Create();
    // Изменяем данные о перезагрузках контроллера в NVS
    // (после синхронизации времени)   
    setReload(); 
    // Инициируеи прием сообщений по nRF24L01
    iniradio();
    // ====================================== 2. Создать очередь и подключить передатчик ===
    // Создаем очередь                                                                    //
    String inMess=queMessa.Create();                                                      //
    // Если не получилось, сообщаем "Очередь не была создана и не может использоваться"   // 
    if (inMess==tQueueNotCreate) Serial.println(tQueueNotCreate);                         //
    // Если очередь получилась, то отмечаем  "Очередь сформирована"                       //
    else Serial.println(tQueueBeformed);                                                  //
    // Подключаем функцию передачи сообщения на периферию                                 //
    queMessa.attachFunction(transQue);                                                    //
    // ===================================================================================== 
    // Инициируем задачи
    xTaskCreatePinnedToCore(  // Принять сообщение нижнего уровня и отправить на сайт 
    vBase,                    // Task function
    "vBase",                  // Task name
    4096,                     // Stack size
    NULL,                     // Parameters passed to the task function
    7,                        // Priority
    NULL,                     // Task handle
    1); 
  
    xTaskCreatePinnedToCore(  // Принять сообщение нижнего уровня и отправить на сайт 
    vHttps,                   // Task function
    nameHttps,                // Task name
    4096,                     // Stack size
    NULL,                     // Parameters passed to the task function
    6,                        // Priority
    NULL,                     // Task handle
    1); 
  
    xTaskCreatePinnedToCore(  // Определить напряжение питания и отправить на сайт 
    vPower,                   // Task function
    "vPower",                 // Task name
    4096,                     // Stack size
    NULL,                     // Parameters passed to the task function
    5,                        // Priority
    NULL,                     // Task handle
    1); 
    
    // Отмечаем завершение инициализации системы
    StateInit=false;
  }

   
  /*
  // Получаем значение напряжения источника питания схемы (Вольт) 
  //float Vbattf = getVbattf();
  //Serial.println(Vbattf, 3);
  
  // Перезагружаем контроллер в случае потери сети WiFi
  //if (!isWiFi)
  //{
  //  Serial.println("Перезагружаем контроллер после потери сети WiFi");
  //  ESP.restart();
  //}

  //saymem();
  */
  // Отмечаем завершение работы фонового цикла работы
  sayln("Loop = %ld", iLoop);
  oNVS.End(nameLoop); 

  vTaskDelay(1500/portTICK_PERIOD_MS);


  // Определяем время работы цикла задачи
  tLoop=millis()-tTime;
  // Отмечаем завершение задачи для сторожевого таймера
  finLoop = true;
  if (inumber == 1) MimicMCUhangEvent("Loop");   
}

// ******************************************************** KvizzyVid17flat ***
