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

// ****************************************************************************
// *                    Построить объект (конструктор класса)                 *
// ****************************************************************************
TTaskNVS::TTaskNVS(STaskNVS *arr,  int size)
{
  arrObj=arr;        // привязали к классу массив параметров задач для хранения
  STaskNVSIze=size;  // запомнили размерность массива
}

void TTaskNVS::printReadings(STaskNVS arr[], int size) 
{
  for (int i = 0; i < size; i++) 
  {
    Serial.println(arr[i].nameTask);
  }
  Serial.println("============================");
  for (int i = 0; i < STaskNVSIze; i++) 
  {
    Serial.println(arrObj[i].nameTask);
    Serial.println(arrObj[i].tBase);
    Serial.println(arrObj[i].Base_duration);
    Serial.println(arrObj[i].Max_duration);
  }
}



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
