/** Arduino-Esp32                                           *** TaskNVS.cpp ***
 * 
 *                                   Обеспечить хранение параметров задач в NVS 
 * 
 * v2.1.0, 20.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 17.12.2026
 * 
**/

#include <Arduino.h>
#include <ArduinoNvs.h>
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
// ****************************************************************************
// *          Проинициализировать (выбрать из NVS) параметры задачи           *
// ****************************************************************************
void TTaskNVS::Init(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, инициализация не выполнена
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    // Выбираем параметры по указанной задаче
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      Serial.print("Выбираем интервалы и счетчик циклов: ");
      arrObj[i].Cikl = NVS.getInt(setName(arrObj[i].nameTask, "Cikl"));    
      Serial.print(setName(arrObj[i].nameTask, "Cikl"));
      Serial.print(" = "); Serial.print(arrObj[i].Cikl); Serial.print(" ");

      arrObj[i].Base_duration = NVS.getInt(setName(arrObj[i].nameTask, "Base"));    
      Serial.print(setName(arrObj[i].nameTask, "Base"));
      Serial.print(" = "); Serial.print(arrObj[i].Base_duration); Serial.print(" ");

      arrObj[i].Max_duration = NVS.getInt(setName(arrObj[i].nameTask, "Max"));    
      Serial.print(setName(arrObj[i].nameTask, "Max"));
      Serial.print(" = "); Serial.print(arrObj[i].Max_duration); Serial.println(" ");
      isSet=true;
      break;
    }
  }
  if (!isSet) 
  {
    Serial.print("Init не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}
// ****************************************************************************
// *                  Вывести текущие значения параметров задач               *
// ****************************************************************************
void TTaskNVS::printReadings() 
{
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    Serial.println("\n============================");
    Serial.printf("Задача:                    %s\n",     arrObj[i].nameTask);
    Serial.printf("Цикл:                      %ld\n",    arrObj[i].Cikl);
    Serial.printf("Начало времени цикла:      %ld ms\n", arrObj[i].start * portTICK_PERIOD_MS);
    Serial.printf("Начало интервала записи:   %ld ms\n", arrObj[i].tBase * portTICK_PERIOD_MS);
    Serial.printf("Длительность цикла:        %ld ms\n", arrObj[i].Base_duration * portTICK_PERIOD_MS);
    Serial.printf("Максимальная длительность: %ld ms\n", arrObj[i].Max_duration * portTICK_PERIOD_MS);
  }
  Serial.println(" ");
}
// ****************************************************************************
// *             Начать отсчет интервала работы цикла задачи в тиках          *
// ****************************************************************************
void TTaskNVS::Start(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, Start не выполнен
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    //Serial.print(arrObj[i].nameTask); 
    //Serial.print(" <> ");
    //Serial.println(nameTaskIn);
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      arrObj[i].Cikl++;    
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
// ****************************************************************************
// *              Пересчитать текущие значения параметров задачи:             *
// *              усредненное и максимальное времена циклов задачи            *
// ****************************************************************************
void TTaskNVS::End(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, End не выполнен
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      // Определяем время работы цикла задачи
      uint32_t duration = xTaskGetTickCount() - arrObj[i].start;
      // Serial.printf("Длительность nameTaskIn: %ld ms\n", duration * portTICK_PERIOD_MS);
      // Пересчитываем усредненное и максимальное значения
      arrObj[i].Base_duration=((arrObj[i].Base_duration+duration)/2);
      // Serial.printf("Среднее      nameTaskIn: %ld ms\n", arrObj[i].Base_duration * portTICK_PERIOD_MS);
      if (duration>arrObj[i].Max_duration) arrObj[i].Max_duration=duration;
      // Serial.printf("Максимальное nameTaskIn: %ld ms\n", arrObj[i].Max_duration * portTICK_PERIOD_MS);
      // По истечении периода перезаписи значений сохраняем данные в NVS
      // и начинаем новый отсчет периода перезаписи
      uint32_t tTime=millis()-arrObj[i].tBase;
      if (tTime>ReWriteNVS) 
      {
        Serial.print("Перезаписываем интервалы: ");
        TaskSet(arrObj[i].nameTask); 
        // При отладке проверяем смену значений очисткой
        // Clear(arrObj[i].nameTask); 
        arrObj[i].tBase=millis();
      }
      isSet=true;
      break;
    }
  }
  if (!isSet) 
  {
    Serial.print("End не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}
// ****************************************************************************
// *            Перезаписать в NVS текущие значения параметров задачи         *
// ****************************************************************************
void TTaskNVS::TaskSet(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, замена не выполнена
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      bool res = NVS.setInt(setName(arrObj[i].nameTask, "Base"), arrObj[i].Base_duration);
      Serial.print(setName(arrObj[i].nameTask, "Base"));
      Serial.print(" = "); Serial.print(arrObj[i].Base_duration); Serial.print(" ");
      if (!res)
      {
        Serial.print("Ошибка NVS.setInt для переменной "); Serial.println(nameVar);
      }
      res = NVS.setInt(setName(arrObj[i].nameTask, "Max"), arrObj[i].Max_duration);
      Serial.print(setName(arrObj[i].nameTask, "Max"));
      Serial.print(" = "); Serial.print(arrObj[i].Max_duration); Serial.print(" ");
      if (!res)
      {
        Serial.print("Ошибка NVS.setInt для переменной "); Serial.println(nameVar);
      }
      res = NVS.setInt(setName(arrObj[i].nameTask, "Cikl"), arrObj[i].Cikl);
      Serial.print(setName(arrObj[i].nameTask, "Cikl"));
      Serial.print(" = "); Serial.print(arrObj[i].Cikl); Serial.println(" ");
      if (!res)
      {
        Serial.print("Ошибка NVS.setInt для переменной "); Serial.println(nameVar);
      }
      // При необходимости трассируем параметры, записанные в NVS
      // Init(arrObj[i].nameTask); 

      isSet=true;
      break;
    }
  }
  if (!isSet) 
  {
    Serial.print("TaskSet не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}
// ****************************************************************************
// *              Обнулить в NVS текущие значения параметров задачи:          *
// *               усредненное и максимальное времена циклов задачи           *
// ****************************************************************************
void TTaskNVS::Clear(char nameTaskIn[10]) 
{
  bool isSet=false;  // false - имя задачи не найдено, очистка не выполнена
  uint32_t Zero=0;
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    // Cохраняем параметры параметры по указанной задаче
    if (String(arrObj[i].nameTask) == String(nameTaskIn))
    {
      bool res = NVS.setInt(setName(arrObj[i].nameTask, "Base"), Zero);
      if (!res)
      {
        Serial.print("Ошибка очистки для переменной "); Serial.println(nameVar);
      }
      res = NVS.setInt(setName(arrObj[i].nameTask, "Max"), Zero);
      if (!res)
      {
        Serial.print("Ошибка очистки для переменной "); Serial.println(nameVar);
      }
      res = NVS.setInt(setName(arrObj[i].nameTask, "Cikl"), Zero);
      if (!res)
      {
        Serial.print("Ошибка очистки для переменной "); Serial.println(nameVar);
      }
      // При необходимости трассируем параметры, записанные в NVS
      Init(arrObj[i].nameTask); 
      isSet=true;
      break;
    }
  }
  if (!isSet) 
  {
    Serial.print("Clear не выполнен, не найдено имя задачи: "); Serial.println(nameTaskIn);
  }
}
// ****************************************************************************
// *    Cформировать из имени задачи и имени переменной имя параметра в NVS   *
// ****************************************************************************
char* TTaskNVS::setName(char nameTaskIn[10], char nameVarIn[5])
{
  memset(nameVar,'\0',14); 
  strcat(nameVar,nameTaskIn); 
  strcat(nameVar,nameVarIn); 
  return nameVar;
}

// ************************************************************ TaskNVS.cpp ***
