// ************************************************** peredacha-na-dalnosti ***
// *                                                                          *
// *  Проверить передачу данных между NRF24L01 и NRF24L01+PA+LNA - передатчик *
// *                                                                          *
// * v1.2.0, 02.12.2026                            Автор:       Труфанов В.Е. *
// * Copyright © 2024 tve                          Дата создания:  09.04.2024 *
// ****************************************************************************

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

int dlsv=1;           // текущий режим проверки дальности связи
int odlsv=0;          // прежний режим проверки дальности связи
uint16_t num=0;       // текущее число, передаваемое в 1 режиме
uint16_t ncikl=0;     // общий счетчик циклов (для 1 режима делитель сообщений на простой текст или число)

void loop1();         // 1 режим: Передать простое сообщение или числа
void loop2();         // 2 режим: Подсчитать количества подтверждений
void sentmode();      // Отметить в сообщении смену режима

//void sentmode2(); 
//char* IntToChar(uint32_t numbIn); 

void setup() 
{
  Serial.begin(115200);              // установили скор.обмена данными 115200 бод
  radio.begin();                     // инициировали работу nRF24L01
  radio.setAutoAck(true);            // Ensure autoACK is enabled
  radio.setRetries(5,15);            // назначили 5 попыток через 1.5 мсек
  radio.setChannel(0x6f);            // установили канал
  radio.openWritingPipe(pipe);       // открыли "трубу" отправки данных
  radio.stopListening();             // прекратили прослушивание
  Serial.println("Setup");           // отметили завершение Setup
}

// (2026-05-08 было замечено, что если оторван провод CE, то
// команда "radio.write(&text, sizeof(text));" не завершается и
// контроллер зависает)

void loop() 
{
  ncikl++;
  // Если произошла смена режима, то отправляем сообщение об этом
  if (dlsv!=odlsv)
  {
    sentmode(); 
    // Сбрасываем счетчик циклов для обеспечения завершения режима
    ncikl=0;
  }
  // Отрабатываем 1 режим
  if (dlsv==1)
  {
    loop1();
    delay(2000);
  }
  // Отрабатываем 2 режим
  else if (dlsv==2)
  {
    loop2();
    //delay(40);
    delay(2000);
  }
  // Отрабатываем неучтенные режимы
  else delay(50);
  // Переключаем режимы при наступлении события завершения режима по счетчику
  if ((dlsv==1)&&(ncikl>9))  dlsv=2;
  //else if ((dlsv==2)&&(ncikl>99)) dlsv=1;
  else if ((dlsv==2)&&(ncikl>9)) dlsv=1;
}

// 1 режим: Передать простое сообщение или число
// (с интервалом в 2 секунды отправляем сообщение до 32 символов)
void loop1() 
{
  uint16_t remainder = ncikl % 2;
  char charArray[8];                  // буфер числа должен быть достаточно большим

  if (remainder==0)
  {
    // Отсылаем число
    ultoa(num,charArray,10);            // 10 — основание (десятичная система)
    bool iyes = radio.write(&charArray, sizeof(charArray));  
    Serial.println(charArray);        // вывели текст в монитор порта
    if (iyes) Serial.println("Успешно");       
    else Serial.println("Неудачно");       
    num++;
  }
  else
  {
    // Отсылаем сообщение в 32 символа
    const char text[] = "Hello МИР! -------------- 31"; 
    radio.write(&text, sizeof(text));  // отослали текст
    Serial.println(text);              // вывели текст в монитор порта
  }
}
// 2 режим: Подсчитать количества подтверждений
// (с интервалом в 40 миллисекунд отправляем сообщение 
// и подсчитываем сколько с успешной доставкой)
void loop2() 
{
  Serial.print(".");
}
// Отметить в сообщении смену режима
void sentmode() 
{
  // Выводим пустую строку
  char charSpace[4]="\n\0"; 
  radio.write(&charSpace, sizeof(charSpace));  
  Serial.println(charSpace); 
  // Выводим заголовок режима
  char charArray[32]; 
  if (dlsv==1) String(dlsvSIMPLE).toCharArray(charArray, sizeof(charArray));
  else if (dlsv==2) String(dlsvNCONFIRM).toCharArray(charArray, sizeof(charArray));
  else {};
  // Подчеркиваем
  radio.write(&charArray, sizeof(charArray));  
  Serial.println(charArray); 
  String(dlsvCH).toCharArray(charArray, sizeof(charArray));
  radio.write(&charArray, sizeof(charArray));  
  Serial.println(charArray); 
  // Обновляем метку режима
  odlsv=dlsv;                  
}



/*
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
*/

// ************************************************** peredacha-na-dalnosti ***
