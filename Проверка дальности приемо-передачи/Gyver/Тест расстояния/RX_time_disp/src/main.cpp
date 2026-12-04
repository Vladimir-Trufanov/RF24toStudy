#include <SPI.h>
#include "nRF24L01.h"
#include "RF24.h"

//-----------дисплей-----------
//#include "TM1637.h"   //библиотека дисплея
//#define CLK 2         //пин дисплея     
//#define DIO 3         //пин дисплея 
//TM1637 disp(CLK, DIO); //обозвать дисплей disp
//--------дисплей-------

// Для Arduino UNO
// RF24 radio(6,7);       // указали номера выводов nRF24L01: CE и CSN
// Для ESP07
RF24 radio(5,15);         // указали номера выводов nRF24L01: CE и CSN
// Для ESP32-C3
// RF24 radio(10,7);      // указали номера выводов nRF24L01: CE и CSN
// Для NodeMCU-32S
// RF24 radio(22,5);      // указали номера выводов nRF24L01: CE и CSN

byte address[][6] = {"1Node", "2Node", "3Node", "4Node", "5Node", "6Node"}; //возможные номера труб
byte pipeNo, gotByte;

void setup() 
{
  Serial.begin(115200);
  //pinMode(4, OUTPUT);
  //digitalWrite(4, 0);
  //disp.init();  // инициализация дисплея
  //disp.set(6);  // яркость (0-7)

  radio.begin();            // активировать модуль
  radio.setAutoAck(0);      // режим подтверждения приёма, 1 вкл 0 выкл
  radio.setRetries(0, 15);  // (время между попыткой достучаться, число попыток)

  radio.setPayloadSize(32); // размер пакета, в байтах

  radio.openReadingPipe(1, address[0]); // хотим слушать трубу 0
  radio.setChannel(0x60);   // выбираем канал (в котором нет шумов!)

  radio.setPALevel (RF24_PA_MIN);     // уровень мощности передатчика. На выбор RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX
  radio.setDataRate (RF24_250KBPS);   // скорость обмена. На выбор RF24_2MBPS, RF24_1MBPS, RF24_250KBPS
  // должна быть одинакова на приёмнике и передатчике!
  // при самой низкой скорости имеем самую высокую чувствительность и дальность!!

  radio.powerUp();        // начать работу
  radio.startListening(); // начинаем слушать эфир, мы приёмный модуль
}

void black_print(String x) 
{
  /*
  disp.point(POINT_OFF);
  // тут измеряется длина строки и соотвествено выводится всё на дисплей
  switch (x.length()) {
    case 1:
      disp.display(0, 18);
      disp.display(1, 18);
      disp.display(2, 18);
      disp.display(3, x[0] - '0');
      break;
    case 2:
      disp.display(0, 18);
      disp.display(1, 18);
      disp.display(2, x[0] - '0');
      disp.display(3, x[1] - '0');
      break;
    case 3:
      disp.display(0, 18);
      disp.display(1, x[0] - '0');
      disp.display(2, x[1] - '0');
      disp.display(3, x[2] - '0');
      break;
  }
  */
}

void loop()
{
  int count = 0;
  volatile long timer = millis();
  while (millis() - timer < 2040) 
  {
    while ( radio.available(&pipeNo)) 
    { // слушаем эфир со всех труб
      radio.read( &gotByte, 1 );         // чиатем входящий сигнал
      count++;
    }
  }
  Serial.println(count);
  String nums = String(round(count));
  //black_print(nums);
  yield();
  delay(40);
}
