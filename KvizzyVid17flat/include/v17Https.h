/** Arduino, Esp32-C3 ****************************************** v17Https.h ***
 * 
 *                                       Отправить сообщение из очереди на сайт  
 * 
 * v1.0.1, 20.11.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 19.11.2026
**/

#pragma once            
#include <Arduino.h>
#include "v17WdtTask.h"  
#include "v17Power.h"  // 5-3511 определить напряжение питания и отправить его в очередь на сайт

#include <WiFi.h>
#include <WiFiMulti.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>

/*
const char *rootCACertificate = R"string_literal(
-----BEGIN CERTIFICATE-----
MIIFgzCCA2ugAwIBAgIORea7A4Mzw4VlSOb/RVEwDQYJKoZIhvcNAQEMBQAwTDEg
MB4GA1UECxMXR2xvYmFsU2lnbiBSb290IENBIC0gUjYxEzARBgNVBAoTCkdsb2Jh
bFNpZ24xEzARBgNVBAMTCkdsb2JhbFNpZ24wHhcNMTQxMjEwMDAwMDAwWhcNMzQx
MjEwMDAwMDAwWjBMMSAwHgYDVQQLExdHbG9iYWxTaWduIFJvb3QgQ0EgLSBSNjET
MBEGA1UEChMKR2xvYmFsU2lnbjETMBEGA1UEAxMKR2xvYmFsU2lnbjCCAiIwDQYJ
KoZIhvcNAQEBBQADggIPADCCAgoCggIBAJUH6HPKZvnsFMp7PPcNCPG0RQssgrRI
xutbPK6DuEGSMxSkb3/pKszGsIhrxbaJ0cay/xTOURQh7ErdG1rG1ofuTToVBu1k
ZguSgMpE3nOUTvOniX9PeGMIyBJQbUJmL025eShNUhqKGoC3GYEOfsSKvGRMIRxD
aNc9PIrFsmbVkJq3MQbFvuJtMgamHvm566qjuL++gmNQ0PAYid/kD3n16qIfKtJw
LnvnvJO7bVPiSHyMEAc4/2ayd2F+4OqMPKq0pPbzlUoSB239jLKJz9CgYXfIWHSw
1CM69106yqLbnQneXUQtkPGBzVeS+n68UARjNN9rkxi+azayOeSsJDa38O+2HBNX
k7besvjihbdzorg1qkXy4J02oW9UivFyVm4uiMVRQkQVlO6jxTiWm05OWgtH8wY2
SXcwvHE35absIQh1/OZhFj931dmRl4QKbNQCTXTAFO39OfuD8l4UoQSwC+n+7o/h
bguyCLNhZglqsQY6ZZZZwPA1/cnaKI0aEYdwgQqomnUdnjqGBQCe24DWJfncBZ4n
WUx2OVvq+aWh2IMP0f/fMBH5hc8zSPXKbWQULHpYT9NLCEnFlWQaYw55PfWzjMpY
rZxCRXluDocZXFSxZba/jJvcE+kNb7gu3GduyYsRtYQUigAZcIN5kZeR1Bonvzce
MgfYFGM8KEyvAgMBAAGjYzBhMA4GA1UdDwEB/wQEAwIBBjAPBgNVHRMBAf8EBTAD
AQH/MB0GA1UdDgQWBBSubAWjkxPioufi1xzWx/B/yGdToDAfBgNVHSMEGDAWgBSu
bAWjkxPioufi1xzWx/B/yGdToDANBgkqhkiG9w0BAQwFAAOCAgEAgyXt6NH9lVLN
nsAEoJFp5lzQhN7craJP6Ed41mWYqVuoPId8AorRbrcWc+ZfwFSY1XS+wc3iEZGt
Ixg93eFyRJa0lV7Ae46ZeBZDE1ZXs6KzO7V33EByrKPrmzU+sQghoefEQzd5Mr61
55wsTLxDKZmOMNOsIeDjHfrYBzN2VAAiKrlNIC5waNrlU/yDXNOd8v9EDERm8tLj
vUYAGm0CuiVdjaExUd1URhxN25mW7xocBFymFe944Hn+Xds+qkxV/ZoVqW/hpvvf
cDDpw+5CRu3CkwWJ+n1jez/QcYF8AOiYrg54NMMl+68KnyBr3TsTjxKM4kEaSHpz
oHdpx7Zcf4LIHv5YGygrqGytXm3ABdJ7t+uA/iU3/gKbaKxCXcPu9czc8FB10jZp
nOZ7BN9uBmm23goJSFmH63sUYHpkqmlD75HHTOwY3WzvUy2MmeFe8nI+z1TIvWfs
pA9MRf/TuTAjB0yPEL+GltmZWrSZVxykzLsViVO6LAUP5MSeGbEYNNVMnbrt9x+v
JJUEeKgDu+6B5dpffItKoZB0JaezPkvILFa9x8jvOOJckvB595yEunQtYQEgfn7R
8k8HWV+LLUNS60YMlOH1Zkd5d9VUWx+tJDfLRVpOoERIyNiwmcUVhAn21klJwGW4
5hpxbqCo8YLoRT5s1gLXCmeDBVrJpBA=
-----END CERTIFICATE-----
)string_literal";
*/

const char *rootCACertificate = R"string_literal(
-----BEGIN CERTIFICATE-----
MIIGFDCCBPygAwIBAgIMKoZ1Nbm6V4YQVr2vMA0GCSqGSIb3DQEBCwUAMFYxCzAJ
BgNVBAYTAkJFMRkwFwYDVQQKExBHbG9iYWxTaWduIG52LXNhMSwwKgYDVQQDEyNH
bG9iYWxTaWduIEdDQyBSNDYgQWxwaGFTU0wgQ0EgMjAyNTAeFw0yNjExMzAwOTA3
NTJaFw0yNzA2MTcwOTA3NTJaMBoxGDAWBgNVBAMTD3d3dy5rd2luZmxhdC5ydTCC
ASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAPhpmOt5IkzyMRSZkEnMRUPa
X2TfNTEhhHxz2yzjp1KoFYB29e1xCFWXHvReNeWkMSBYHt2q29+P92i0XjwIkWmE
d3XqJwE/2OLDImWQUSQ9CLuydjTa5HvLy/8iDmZ1JMZHnhHuTjAewcZ4ggsN91Uz
swDUZTQ7gmx7qoWiBQCyLROO+YB6DqtB4oKhXrC37CLpFBaZ76/xLeGik90EyLNj
Xm531yuSWmMZqLksQdDbOlZk2ue2uRQnTjBy/VZFdexIMbI4CuEsJfMbqZ3xwkl3
wLsPt0/30yvEsDWGr2QaJ14XuOJy1xEL3uAL/AYjLCXAhadHqZP3w+XC8gCAXMcC
AwEAAaOCAxwwggMYMA4GA1UdDwEB/wQEAwIFoDAMBgNVHRMBAf8EAjAAMIGbBggr
BgEFBQcBAQSBjjCBizBKBggrBgEFBQcwAoY+aHR0cDovL3NlY3VyZS5nbG9iYWxz
aWduLmNvbS9jYWNlcnQvZ3NnY2NyNDZhbHBoYXNzbGNhMjAyNS5jcnQwPQYIKwYB
BQUHMAGGMWh0dHA6Ly9vY3NwLmdsb2JhbHNpZ24uY29tL2dzZ2NjcjQ2YWxwaGFz
c2xjYTIwMjUwEwYDVR0gBAwwCjAIBgZngQwBAgEwRQYDVR0fBD4wPDA6oDigNoY0
aHR0cDovL2NybC5nbG9iYWxzaWduLmNvbS9nc2djY3I0NmFscGhhc3NsY2EyMDI1
LmNybDAnBgNVHREEIDAegg93d3cua3dpbmZsYXQucnWCC2t3aW5mbGF0LnJ1MB8G
A1UdIwQYMBaAFKNMrLG/tIjti3TYXzQ4yekKJZ57MBMGA1UdJQQMMAoGCCsGAQUF
BwMBMB0GA1UdDgQWBBQ+x0e51tj3s2BD3GQgyAjiBJgNwDCCAX4GCisGAQQB1nkC
BAIEggFuBIIBagFoAHYAHJ9oLOn68EVpUPgbloqH3dsyENhM5siy44JSSsTPWZ8A
AAGiK7X23gAABAMARzBFAiBdQLjKmBejy1xr7CwBeB0v5TnJeJp4ULE4/nwGo6QR
WgIhANpg5jgUndtY5A2fl33GCdxmGtXyA07cDntXB9UdzTsKAHUAABpdGhwtk3W2
SFV4+C9xoa5u7zl9KXyK4xV7yt7hoB4AAAGiK7X2AwAABAMARjBEAiAv1ivh/+9T
HufUhGMz3oLPISNVs3kRgQokAgkWrqQVXQIgPbkMzmzdnX0UYbWmn76UtBm5rJBm
ubQD95cZRU4R1kAAdwBgTJqven93XwHUBvySDciZ6wscffjJUhv6+hd3O5eLyQAA
AaIrtfZcAAAEAwBIMEYCIQCUZ1eo+mbgD+CHuHXacL84rVhvJklF4j2fPbBCcqNe
LQIhAN60xsOLJgBBHfZU7TOv6BPAmGOqVSxfNXvx5KNJitSBMA0GCSqGSIb3DQEB
CwUAA4IBAQBivjwzwuSc0go8t9Heo7gVa3oMIzUXzTmX4ADLbnOVXm/+ug1QR04E
Ev3vkTan4k+7eTIEfxz5yuo2j2K2ztZjqZM5gwfTPhto6dcoJmJ7hKd8sEm8wmrC
0tyY7zp3dGQ1eKrU9rMdcHKvTbPdLGxUawwSHGJGO//asE4hjHsfKEv5cSSi0SvL
Wv/gG6CoM/BWu1NHJ2Z87pKK5S0ERKpHnC7j9M/bA8AwIffbp1mHfVai9M2EY1it
rLKpZTgxlz/h9YmoUDYOqmVlozQ7/gAi2noRPn25Bk0ZSugyHWxZcUvM0j2TF5XX
2YE8iH+yLkWfID7EsFikfQ2rQ+kD/249
-----END CERTIFICATE-----
)string_literal";

char tBuffer[128]; // буфер сообщения на 127 символов и завершающий ноль

int HostQuery(String parm); 

void vHttps(void* pvParameters) 
{
   for ( ;; )
   {
      // Отмечаем начало нового цикла задачи
      iHttps++;
      uint32_t tTime=millis();
      
      // Выполняем задачу
      Serial.println("vHttps");

      /*
      // Выбираем сообщение из очереди
      strcpy(tBuffer, queMessa.Receive());
      // Формируем запрос к странице "State" сайта, если сообщение получено
      String parm=String(tBuffer);
      if (parm!=tQueueEmptyReceive)
      {
        if (parm==tErrorReceiving)
        {
          // Формируем параметр об ошибке приема
          // http://localhost:100/State/?cycle=1953&num=9&ctrl=206&sjson={"error":"tQueueEmptyReceive"}     
          parm="?cycle="+String(iHttps)+"&num=9&ctrl=207&sjson={\"error\":\"tQueueEmptyReceive\"}";
        }
        // -------------------------------------------------------------------------------------------------------------------
        // http://localhost:100/State/?cycle=21&num=5&ctrl=204&sjson={"trkpt":{"lat":61856308,"lon":33396584,"color":"white"}}
        // https://kwinflat.ru/State/?cycle=7&num=5&ctrl=203&sjson={"trkpt":{"lat":52518611,"lon":13376111,"color":"yellow"}}
        // http://localhost:100/State/?cycle=114&num=6&ctrl=207&sjson={"dht22":{"humi":87,"tempC":264}}   
        // -------------------------------------------------------------------------------------------------------------------
        //Serial.print("Из очереди: "); Serial.println(parm);
        printTime(); 
        float Vbattf = getVbattf();
        Serial.println(Vbattf, 3);

        HostQuery(parm);
      }
      */
      vTaskDelay(5000/portTICK_PERIOD_MS);
      // Определяем время работы цикла задачи
      tHttps=millis()-tTime;
      // Отмечаем завершение задачи для сторожевого таймера
      finHttps = true;
      if (inumber == 4) MimicMCUhangEvent("vHttps");   
   }
}

int HostQuery(String parm) 
{
  int Result=0;
  NetworkClientSecure *client = new NetworkClientSecure;
  if (client) 
  {
    client->setCACert(rootCACertificate);
    {
      HTTPClient https;
      //Serial.println("[HTTPS] начат сеанс ...");
      //String url="https://kwinflat.ru/Vid17b/";
      //String url="https://kwinflat.ru/State/";
      String url="https://kwinflat.ru/State/"+parm;
      if (https.begin(*client, url)) 
      {  
        // Serial.println("[HTTPS] GET-запрос отправляется ...");
        // Запускаем соединение и отправляем HTTP-заголовки
        int httpCode = https.GET();
        // Если ответ положительный (HTTP-запрос обработан сервером и получен ответ от него)
        if (httpCode > 0) 
        {
          // Serial.printf("[HTTPS] код ответа... code: %d\n", httpCode);
          // 200 или 301, хорошо
          if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) 
          {
            String payload = https.getString();
            Serial.println("--------- Начало страницы --------------------------------------------");
            Serial.println(payload);
            Serial.println("--------- Завершение страницы ----------------------------------------");
          }
        } 
        // Если ответ отрицательный (ошибка)
        else 
        {
          Serial.printf("[HTTPS] GET... не прошёл, ошибка: %s\n", https.errorToString(httpCode).c_str());
        }
        https.end();
      } 
      else 
      {
        Serial.printf("[HTTPS] не удалось подключиться\n");
      }
    }
    delete client;
  } 
  else 
  {
    Serial.println("Не удалось создать защищенного клиента");
  }
  return Result;
}

// ************************************************************* v17Https.h ***
