#include <Arduino.h>
#include <ESP8266WiFi.h>

#define LED_BUILTIN2 2

void blink(); 
void ViewInfo();

void setup() 
{
  //Serial.begin(115200);
  //while (!Serial) 
  //{
  //  // Wait for serial port to connect. Needed for native USB port only
  //  delay(100);
  //}
  pinMode(LED_BUILTIN2, OUTPUT);
  digitalWrite(LED_BUILTIN2, HIGH);   
  }

void loop() 
{
  delay(5000);
  //ViewInfo();
  blink();
}

void blink() 
{
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(200);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
  delay(200);                      
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(200);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
  delay(200);                      
  digitalWrite(LED_BUILTIN2, LOW);   
  delay(200);                       
  digitalWrite(LED_BUILTIN2, HIGH);   
}

void ViewInfo() 
{
  Serial.println("\nESP8266 Parameters:");
  Serial.println("-------------------");
  
  // Информация о чипе
  Serial.print("Chip ID:     ");
  Serial.println(ESP.getChipId());
  
  // MAC-адрес
  Serial.print("MAC-Address: ");
  String mac = WiFi.macAddress();
  Serial.println(mac);

  Serial.print("Formated:    ");
  Serial.print("{");
  int index = 0;
  for(int i=0; i<6; i++)
  {
    Serial.print("0x");
    Serial.print(mac.substring(index, index+2));
    if(i<5)
    {
      Serial.print(", ");
    }
    index += 3;
  }
  Serial.println("}");

  // Реальный размер флеш-памяти
  uint32_t realSize = ESP.getFlashChipRealSize();
  Serial.printf("Размер флеш-памяти: %u байт\n", realSize);
  Serial.println("-------------------");
}
