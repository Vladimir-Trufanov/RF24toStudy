// ************************************************** peredacha-na-dalnosti ***
// *                                                                          *
// *  Проверить передачу данных между NRF24L01 и NRF24L01+PA+LNA - передатчик *
// *                                                                          *
// * v1.1.0, 01.12.2026                            Автор:       Труфанов В.Е. *
// * Copyright © 2024 tve                          Дата создания:  09.04.2024 *
// ****************************************************************************

/**
 * Замечания:
 * 
 * Один из модулей является передатчиком и отправляет сообщение Hello World на 
 * приёмник и число поочередно. Приёмник выводит сообщение в монитор порта. 
 * В данном примере модули используют канал 0x6f.
 * 
**/ 

#include <Arduino.h>
#include <SPI.h>                      // подключили библиотеку SPI
#include <nRF24L01.h>                 // подключили библиотеку nRF24L01
#include <RF24.h>                     // подключили библиотеку RF24

#include <with_nRF24L01.h>   

// Для Arduino UNO
RF24 radio(6,7);                      // указали номера выводов nRF24L01: CE и CSN

// Устанавливаем адрес "трубы" - адрес передатчика и явно указываем компилятору, 
// что литерал имеет тип unsigned long (как минимум 32 бита) 
// для предотвращения неявного усечения значения
const uint32_t pipe = (uint32_t)0x7878787878; 

int dlsv=1;                            // текущий режим проверки дальности связи
int odlsv=0;                           // прежний режим проверки дальности связи

void sentmode2(); 
char* IntToChar(uint32_t numbIn); 

void setup() 
{
   Serial.begin(115200);              // установили скор.обмена данными 115200 бод
   radio.begin();                     // инициировали работу nRF24L01
   radio.setChannel(0x6f);            // установили канал
   radio.openWritingPipe(pipe);       // открыли "трубу" отправки данных
   radio.stopListening();             // прекратили прослушивание
   Serial.println("Setup");           // отметили завершение Setup
}
// (2026-05-08 было замечено, что если оторван провод CE, то
// команда "radio.write(&text, sizeof(text));" не завершается и
// контроллер зависает)


uint16_t i=0;
uint16_t j=0;
uint16_t ncikl=0;
int counter = 0;
char charNumby[10]; // char[9]+'\0'

// 1 режим: Передача простого сообщения или числа
// (с интервалом в 5 секунд отправляем сообщение до 32 символов)

void loop1() 
{
  uint16_t remainder = i % 2;
  char charArray[8];                  // буфер числа должен быть достаточно большим

  delay(5000);
  if (remainder==0)
  {
    // Отсылаем число
    ultoa(j,charArray,10);            // 10 — основание (десятичная система)
    radio.write(&charArray, sizeof(charArray));  
    Serial.println(charArray);        // вывели текст в монитор порта
    j++;
  }
  else
  {
    // Отсылаем сообщение в 32 символа
    const char text[] = "Hello МИР! -------------- 31"; 
    radio.write(&text, sizeof(text));  // отослали текст
    Serial.println(text);              // вывели текст в монитор порта
  }
  i++;
}

void sentmode() 
{
  char charSpace[4]="\n\0"; 
  radio.write(&charSpace, sizeof(charSpace));  
  Serial.println(charSpace); 
  
  char charArray[32]; 
  if (dlsv==1) String(dlsvSIMPLE).toCharArray(charArray, sizeof(charArray));
  else if (dlsv==2) String(dlsvNCONFIRM).toCharArray(charArray, sizeof(charArray));
  else {};
  radio.write(&charArray, sizeof(charArray));  
  Serial.println(charArray); 
  String(dlsvCH).toCharArray(charArray, sizeof(charArray));
  radio.write(&charArray, sizeof(charArray));  
  Serial.println(charArray); 
  odlsv=dlsv;                  
}

void loop() 
{
  ncikl++;
  // Если произошла смена режима, то отправляем сообщение об этом
  if (dlsv!=odlsv)
  {
    sentmode(); 
  }
  loop1();

  if (j>5)
  {
    dlsv=2;
    sentmode(); 
    delay(1);



    sentmode2();
    IntToChar(counter);
    radio.write(&charNumby, sizeof(charNumby));  
    Serial.println(charNumby); 



    j=0;
    dlsv=1;
    sentmode(); 
  }
}


void sentmode2() 
{
  radio.setRetries(0,0); // by default nrf tries 15 times. Change to no retries to measure strength

  char buffer[32];
  counter = 0;

  for(int i=0; i<10; i++)
  {
    int status = radio.write(buffer,32); // send 32 bytes of data. It does not matter what it is
    Serial.print(counter); Serial.println("*"); 
    if (status) 
    {
      counter++;
    }

    delay(500); // try again in 1 millisecond
  }

  // if counter > 80 signal strength is great
  {

  }

  // else if counter > 60 signal strength is good
  {

  }

// etc

radio.setRetries(5,15); // change back to its default when done.
}

// ****************************************************************************
// *            Преобразовать беззнаковое  целое в строку символов            *
// ****************************************************************************
char* IntToChar(uint32_t numbIn) 
{
  uint32_t numby=numbIn;
  memset(charNumby,'\0',10); 
  if (numby>999999999) numby=999999999;
  String(numby).toCharArray(charNumby,10);
  return charNumby;
}


// ************************************************** peredacha-na-dalnosti ***
