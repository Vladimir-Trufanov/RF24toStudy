/** Arduino, Esp32 ******************************************** v17Define.h ***
 * 
 *                 Определить переменные и константы исполнительного приложения 
 *                  промежуточного уровня умного хозяйства на контроллере ESP32
 * 
 * v4.5.2, 19.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2024 tve      sla6en9edged             Дата создания: 26.10.2024
**/

// Простые числа: https://calculat.io/ru/number/prime/3000--5000
// Preferences:   https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/preferences.html

#pragma once            
#include <Arduino.h>
#include <ArduinoNvs.h>

// Определяем id текущего контроллера в умном хозяйстве
#define CONTROLLER 206  // 'Esp32 от подвала' = "env:nodemcu-32s" 

// "DachaSad"     - камера для съёмок на природе
// "OknoNaDorogu" - камера из окна на дорогу
// "DachaSad"     - ESP32-CAM, контроллер №1
// "ESP_75C391"   - ESP32-CAM, контроллер №3
// "ESP_A7E119"   - ESP32-CAM, контроллер №6
// #define soft_ap_ssid "OtPodvala" 

// 2025-09-04 json-сообщения передаются через параметры запросов и записываются 
//            в базу данных в полном виде (с фигурными скобками в начале и в 
//            завершении json-сообщения)
// -------------------------------------------------------------------------------------------------------------------
// http://localhost:100/State/?cycle=21&num=5&ctrl=204&sjson={"trkpt":{"lat":61856308,"lon":33396584,"color":"white"}}
// https://kwinflat.ru/State/?cycle=7&num=5&ctrl=203&sjson={"trkpt":{"lat":52518611,"lon":13376111,"color":"yellow"}}
// http://localhost:100/State/?cycle=114&num=6&ctrl=207&sjson={"dht22":{"humi":87,"tempC":264}}   
// -------------------------------------------------------------------------------------------------------------------

// Ответы State на ошибки:

// '{"exit":200}'  - не разобран номер цикла контроллера 'cycle'
// '{"exit":201}'  - не разобран тип сообщения 'num'
// '{"exit":202}'  - не разобран номер контроллера 'ctrl'
// '{"exit":203}'  - не выделено json-сообщение на приёме 'sjson'

// '{"exit":216}'  - если все параметры отсутствуют, то считаем что вошли на 
//                   State в режиме просмотра последних обращений контроллеров

// Реестр образцов(типов) json-сообщений на State (по параметру num в запросе):
// 3  -> s_DHT11,    '{"dht11":{"humi":46,"tempC":248}}'                           // влажность = 46%, температура = 24.8°C  
// 4  -> s_GPXwpt,   '{"wpt":{"lat":52518611,"lon":13376111}}'                     // координаты путевой точки: широта 52.518611, долгота 13.376111
// 5  -> s_GPXtrkpt, '{"trkpt":{"lat":61856308,"lon":33396584,"color":"white"}}'   // точка трека: широта 61.856308, долгота 33.396584, цвет белый
// 6  -> s_DHT22,    '{"dht22":{"humi":87,"tempC":264}}'                           // влажность = 87%, температура = 26.4°C  
// 7  -> s_Water,    '{"water":{"level":697}}                                      // уровень воды = 697 единиц (0-1023)                                          
// 8  -> s_POWER     '{"vcc":{"power":491}}                                        // напряжение батареи 4.91В     

// Примеры запросов к State от контроллеров и ответов State:

// num=5 - точка трека от Sim900 в автомобиле (виртуального контроллера)
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=21&num=5&ctrl=204&sjson={"trkpt":{"lat":61856308,"lon":33396584,"color":"white"}}
// <State>{"cycle":21}{"num":5}{"ctrl":204}{"sjson":{"trkpt":{"lat":61856308,"lon":33396584,"color":"white"}}}</State>

// num=6 - влажность и температура с датчика DHT22 в подвале
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=114&num=6&ctrl=207&sjson={"dht22":{"humi":87,"tempC":264}}   <-запрос
// <State>{"cycle":114}{"num":6}{"ctrl":207}{"sjson":{dht22":{"humi":87,"tempC":264}}}</State>    <-ответ

// num=7 - уровень воды в подвале
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=17&num=7&ctrl=207&sjson={"water":{"level":697}}              <-запрос
// <State>{"cycle":17}{"num":7}{"ctrl":207}{"sjson":{"water":{"level":697}}}</State>              <-ответ

// num=8 - напряжение питания контроллера и датчиков в подвале
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=19&num=8&ctrl=207&sjson={"vcc":{"power":491}}                <-запрос
// <State>{"cycle":19}{"num":8}{"ctrl":207}{"sjson":{"vcc":{"power":491}}}</State>                <-ответ

// num=8 - напряжение питания контроллера в квартире (для приёма даанных из подвала)
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=1953&num=8&ctrl=206&sjson={"vcc":{"power":337}}              <-запрос
// <State>{"cycle":1953}{"num":8}{"ctrl":206}{"sjson":{"vcc":{"power":337}}}</State>              <-ответ

// num=9 - "Ошибка при приёме сообщения из очереди"  
// ---------------------------------------------------------------------
// http://localhost:100/State/?cycle=1953&num=9&ctrl=206&sjson={"error":"tQueueEmptyReceive"}     <-запрос
// <State>{"cycle":1953}{"num":8}{"ctrl":206}{"sjson":{"vcc":{"power":337}}}</State>              <-ответ

// --------------------------------------------------------------------- 

// Информация к размышлению:
// -------------------------

// 2025-11-04 вид запроса, введенный вручную 
// https://probatv.ru/State/?cycle=7&num=5&ctrl=204&sjson={"trkpt":{"lat":52518611,"lon":13376111,"color":"yellow"}}

// 2025-11-04 вид запроса, считанный из URL сайта в Edge и Google Chrome
// https://probatv.ru/State/?cycle=7&num=5&ctrl=204&sjson={%22trkpt%22:{%22lat%22:52518611,%22lon%22:13376111,%22color%22:%22yellow%22}}

// 2025-11-04 вид запроса, считанный из URL сайта в Yandex
// https://probatv.ru/State/?cycle=7&num=5&ctrl=204&sjson=%7B%22trkpt%22:%7B%22lat%22:52518611,%22lon%22:13376111,%22color%22:%22yellow%22%7D%7D

// 2 репозитария, которые могут пригодиться в будущем
// https://github.com/lbussy/LCBUrl
// https://github.com/plageoj/urlencode
//
/*

// Таблица мест размещения контроллеров
$aPlaces=[
  [ 11,1,'На площадку из гостиной'],
  [ 12,1,'На дорогу с балкона'],
  [ 13,2,'Во двор дачи'],
  [ 14,2,'С дачи на дорогу'],
  [ 15,2,'На стене веранды'],
  [ 16,3,'В автомобиле'],
  [ 17,4,'На сайте'],
  [ 18,4,'В квартире по подвалу'],
  [ 19,4,'В кладовой подвала'],
];

// Таблица типов контроллеров
$aControllersType=[
  [ 101,'Esp32-CAM'],
  [ 102,'Arduino Pro Mini'],
  [ 103,'Esp01'],
  [ 104,'Sim900'],
  [ 105,'Virt'],
  [ 106,'Esp32-C3 Super Mini'],
  [ 107,'Piranha Pro Mini'],
];

// Таблица контроллеров
$aControllers=[
  [ 201,101,13,'Esp32-CAM во двор дачи'],  
  [ 202,103,15,'Esp01 на стене веранды'],  
  [ 203,104,16,'Sim900 в автомобиле'],  
  [ 204,105,17,'Виртуальный контроллер'],  
  [ 205,101,14,'Esp32-CAM на дорогу к даче'],         
  [ 206,106,18,'Esp32 от подвала'],  
  [ 207,107,18,'Piranha Pro Mini в подвале'],  
];

// Таблица типов датчиков
$aSensorsType=[
  [ 501,'DHT11'],         
  [ 502,'DHT22'],       
  [ 503,'V.KEL TTL'],       
  [ 504,'Water'],       // уровень воды       
  [ 505,'VCC'],         // напряжение питания схемы       
];
*/

// ****************************************************************************
// *                 Обеспечить хранение учетных данных в NVS                 *
// ****************************************************************************

// Определяем задачи и объект хранения переменных задач в NVS 
#include "TaskNVS.h"

char nameLoop[10]  = "loop";    // фоновая основная задача  
char nameBase[10]  = "vBase";   // приём сообщений по радио с нижнего уровня   
char nameHttps[10] = "vHttps";  // отправка сообщений из очереди на сайт
#define TaskCount    3          // количество задач с хранением переменных  

STaskNVS taski[TaskCount] = 
{
  {"loop",   0, 0, 0, 0},
  {"vBase",  0, 0, 0, 0},
  {"vHttps", 0, 0, 0, 0},
};
TTaskNVS oNVS(taski,TaskCount);

uint32_t tReWriteNVS=12000; // интервал перезаписи NVS = 2 мин
bool res;

uint32_t tPower=millis();    // начальная временная точка отсчета интервала для записи в NVS
uint32_t Power_duration;     // усредненная длительность задачи vPower (ms)
uint32_t Pmax_duration;      // максимальная длительность задачи vPower

uint32_t tBase=millis(); uint32_t Base_duration; uint32_t Basemax_duration;

void tPowerInit() 
{
  Power_duration = NVS.getInt("Power_duration");    
  sayln("Power_duration = %ld", Power_duration); 
  Pmax_duration = NVS.getInt("Pmax_duration");    
  sayln("Pmax_duration  = %ld", Pmax_duration); 
}

void tPowerSet() 
{
  //Power_duration=91;
  //Pmax_duration=175;
  res = NVS.setInt("Power_duration", Power_duration);
  res = NVS.setInt("Pmax_duration", Pmax_duration);
}

void tBaseInit() 
{
  Base_duration = NVS.getInt("Base_duration");    
  sayln("Base_duration = %ld", Base_duration); 
  Basemax_duration = NVS.getInt("Basemax_duration");    
  sayln("Basemax_duration  = %ld", Basemax_duration); 
}

void tBaseSet() 
{
  res = NVS.setInt("Base_duration", Base_duration);
  res = NVS.setInt("Basemax_duration", Basemax_duration);
}

/*
// Управляем включением задач
#define tmr_LEAD
#define tmr_STATE   
#define tmr_STREAM

// Определяем сайт умного хозяйства  
//String SiteHost="/home/u542632";
String urlHome   = "https://probatv.ru";
String urlLead   = "Lead40";
String urlStream = "Stream40";
String urlState  = "State40";
*/

/*
// Значения чисел, считанных из последовательного порта, 
// иммитирующие ошибочные ситуации 
#define loopingLed4      1     // зацикливание задачи vLed4
#define loopingState     2     // зацикливание задачи vState
#define loopingCore1     3     // зацикливание задачи vCore1
#define loopingCore0     4     // зацикливание задачи vCore0
//#define disaflashing33  51     // отключение мигания контрольного светодиода
//#define enabflashing33  52     // включение мигания контрольного светодиода

// Управление трассировкой сообщений к State 
#define enabTrassState   53    // включение трассировки сообщений к State
#define disaTrassState   54    // отключение 
*/

/*
bool toTrassState=false;       // "выключена трассировка сообщений к State" 
bool fromTrassState=false;     // "выключена трассировка ответов от State" 

// Инициируем счетчики циклов задач (от 0 до 4 294 967 295)
// и флаги включения режимов работы 
uint32_t iLead=0;   // запрос к странице Lead
uint32_t iState=0;  // запрос к странице State

*/

/*
// Определяем число, которое будет считываться в основном цикле
// с последовательного порта - команду инициирования зависания процессора
volatile int iCreateSit;
// Определяем временную метку сообщения о зависании процессора
volatile int mitMimic=millis();
// Имитируем событие зависания процессора
void MimicMCUhangEvent(String NameTask)
{
   while (true)
   {
      int mitMimici=millis();
      if ((mitMimici-mitMimic)>1005)
      {
         Serial.print(NameTask);
         Serial.println(": зависание процессора!!!");
         mitMimic = mitMimici;
      }
   }
}
*/

// ************************************************************** v17Define.h ***
