/** Arduino-Esp32                                           *** TaskNVS.cpp ***
 * 
 *                                   Обеспечить хранение параметров задач в NVS 
 * 
 * v2.0.0, 17.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 17.12.2026
 * 
**/

#include "Arduino.h"
#include "TaskNVS.h" 
//#include "says.h"

// ****************************************************************************
// *                    Построить объект (конструктор класса)                 *
// ****************************************************************************
TTaskNVS::TTaskNVS(STaskNVS *arr,  int size, uint32_t ReWrite)
{
  arrObj=arr;          // привязали к классу массив параметров задач для хранения
  STaskNVSIze=size;    // запомнили размерность массива
  ReWriteNVS=ReWrite;  // переопределили интервал перезаписи NVS (по умолчанию 2 мин)
}

void TTaskNVS::printReadings(STaskNVS arr[]) 
{
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    Serial.println(arr[i].nameTask);
  }
  Serial.println("============================");
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    Serial.println(arrObj[i].nameTask);
    Serial.println(arrObj[i].start);
    Serial.println(arrObj[i].tBase);
    Serial.println(arrObj[i].Base_duration);
    Serial.println(arrObj[i].Max_duration);
  }
}

/*
void TTaskNVS::Init() 
{
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    Serial.println(arrObj[i].nameTask);
    Serial.println(arrObj[i].tBase);
    Serial.println(arrObj[i].Base_duration);
    Serial.println(arrObj[i].Max_duration);
  }

  Power_duration = NVS.getInt("Power_duration");    
  sayln("Power_duration = %ld", Power_duration); 
  Pmax_duration = NVS.getInt("Pmax_duration");    
  sayln("Pmax_duration  = %ld", Pmax_duration); 
}
*/

void TTaskNVS::Start(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, Start не выполнен
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    //Serial.print(arrObj[i].nameTask); 
    //Serial.print(" <> ");
    //Serial.println(nameTaskIn);
    // Cохраняем параметры параметры по указанной задаче
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      arrObj[i].start = xTaskGetTickCount();
      isSet=true;
      break;
    }
  }
  //if (!isSet) sayln("Имя задачи %s не найдено, Start не выполнен",nameTaskIn);
  if (!isSet) 
  {
    Serial.print("Start не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}

void TTaskNVS::End(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, End не выполнен
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    // Cохраняем параметры параметры по указанной задаче
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      // Определяем время работы цикла задачи
      uint32_t duration = xTaskGetTickCount() - arrObj[i].start;
      Serial.printf("Длительность nameTaskIn: %ld ms\n", duration * portTICK_PERIOD_MS);
      // Пересчитываем усредненное и максимальное значения
      arrObj[i].Base_duration=((arrObj[i].Base_duration+duration)/2);
      Serial.printf("Среднее      nameTaskIn: %ld ms\n", arrObj[i].Base_duration * portTICK_PERIOD_MS);
      if (duration>arrObj[i].Max_duration) arrObj[i].Max_duration=duration;
      Serial.printf("Максимальное nameTaskIn: %ld ms\n", arrObj[i].Max_duration * portTICK_PERIOD_MS);
      // По истечении периода перезаписи значений сохраняем данные в NVS
      // и начинаем новый отсчет периода перезаписи
      uint32_t tTime=millis()-arrObj[i].tBase;
      if (tTime>ReWriteNVS) 
      {
        Serial.println("Перезаписываем интервалы");
        //tPowerSet();
        arrObj[i].tBase=millis();
      }
      isSet=true;
      break;
    }
  }
  //if (!isSet) sayln("Имя задачи %s не найдено, Start не выполнен",nameTaskIn);
  if (!isSet) 
  {
    Serial.print("End не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}

/*
void TTaskNVS::TaskSet(char[10] nameTaskIn, uint32_t Base_durationIn, uint32_t Max_durationIn) 
{
  bool isSet=false;  // false - имя задачи не найдено, замена не выполнена
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    // Cохраняем параметры параметры по указанной задаче
    if (arrObj[i].nameTask == nameTaskIn)
    {
      //bool res = NVS.setInt("Power_duration", Power_duration);
      //res = NVS.setInt("Pmax_duration", Pmax_duration);
    }

    / *
    // Cохраняем параметры параметры по указанной задаче
    if (arrObj[i].nameTask)
    Serial.println(arrObj[i].nameTask);
    Serial.println(arrObj[i].tBase);
    Serial.println(arrObj[i].Base_duration);
    Serial.println(arrObj[i].Max_duration);
    * /
  }
  //Power_duration=91;
  //Pmax_duration=175;
  //res = NVS.setInt("Power_duration", Power_duration);
  //res = NVS.setInt("Pmax_duration", Pmax_duration);
}
*/

/*
void tPowerSet() 
{
  //Power_duration=91;
  //Pmax_duration=175;
  res = NVS.setInt("Power_duration", Power_duration);
  res = NVS.setInt("Pmax_duration", Pmax_duration);
}
*/







/*
// ****************************************************************************
// *                    Построить объект (конструктор класса)                 *
// ****************************************************************************
TMems::TMems(int i)
{
  ii=i;
}
// ****************************************************************************
// *                        Зафиксировать состояние памяти                    *
// ****************************************************************************
void TMems::Fix()
{
  HeapSize  = ESP.getHeapSize();
  FreeHeap  = ESP.getFreeHeap();
  PsramSize = ESP.getPsramSize();
  FreePsram = ESP.getFreePsram();
}
// ****************************************************************************
// *                          Показать изменения в памяти                     *
// ****************************************************************************
void TMems::Diff()
{
  CurFreeHeap  = ESP.getFreeHeap();
  CurFreePsram = ESP.getFreePsram();
  
  //Serial.println("");
  printf("Доступная память в куче:         %u\n", FreeHeap);
  printf("Оставшаяся память в куче:        %u\n", CurFreeHeap);
  printf("Доступная память уменьшилась на: %u\n\n", FreeHeap-CurFreeHeap);
  
  //printf("Количество свободной PSRAM:      %d\n", FreePsram);
  //printf("Оставшаяся свободная PSRAM:      %d\n", CurFreePsram);
  //printf("Свободная PSRAM уменьшилась на:  %u\n\n", FreePsram-CurFreePsram);
}
// ****************************************************************************
// *                          Показать память в моменте                       *
// ****************************************************************************
void TMems::View()
{
  printf("Оставшаяся память в куче:        %lu\n", ESP.getFreeHeap());
  printf("Оставшаяся свободная PSRAM:      %ld\n", ESP.getFreePsram());
}
// ****************************************************************************
// *                 Показать зафиксированную информацию по памяти            *
// ****************************************************************************
void TMems::FixView()
{
  printf("Общий размер ВСТРОЕННОЙ памяти:  %u\n", HeapSize);
  printf("Общий размер SPI PSRAM:          %u\n", PsramSize);
  printf("Доступная память в куче:         %u\n", FreeHeap);
  printf("Количество свободной PSRAM:      %d\n", FreePsram);
}
*/
// ************************************************************ TaskNVS.cpp ***
