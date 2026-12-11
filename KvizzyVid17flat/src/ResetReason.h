/** Arduino, ESP32, C/C++ *************************************** v17WiFi.h ***
 * 
 *                                Вывести информацию о перезагрузке контроллера 
 * 
 * v1.2.0, 11.12.2026                                 Автор:      Труфанов В.Е.
 * Copyright © 2026 tve                               Дата создания: 26.02.2026
 * 
**/

#include <esp_system.h>
#include <Arduino.h>

// https://github.com/espressif/arduino-esp32/blob/master/libraries/ESP32/examples/ResetReason/ResetReason/ResetReason.ino 
// Authors: Evandro Luis Copercini - 2017, tve - 2026

#if CONFIG_IDF_TARGET_ESP32  // ESP32/PICO-D4
#include "esp32/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S2
#include "esp32s2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C2
#include "esp32c2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C3
#include "esp32c3/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S3
#include "esp32s3/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C6
#include "esp32c6/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32H2
#include "esp32h2/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32P4
#include "esp32p4/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C5
#include "esp32c5/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32C61
#include "esp32c61/rom/rtc.h"
#elif CONFIG_IDF_TARGET_ESP32S31
#include "esp32s31/rom/rtc.h"
#else
#error Target CONFIG_IDF_TARGET is not supported
#endif

void print_reset_reason(int reason) 
{
  switch (reason) 
  {
    case 1:  Serial.print("POWERON_RESET - cброс при включении питания"); break;           // Vbat power on reset
    case 3:  Serial.print("SW_RESET - программный сброс ядра контроллера"); break;         // Software reset digital core
    case 4:  Serial.print("OWDT_RESET - сброс ядра по устаревшему таймеру"); break;        // Legacy watch dog reset digital core
    case 5:  Serial.print("DEEPSLEEP_RESET - сброс в режиме глубокого сна"); break;        // Deep Sleep reset digital core
    case 6:  Serial.print("SDIO_RESET - сброс ядра с помощью модуля SLC"); break;          // Reset by SLC module, reset digital core
    case 7:  Serial.print("TG0WDT_SYS_RESET - сброс по 0-му сторожевому таймеру"); break;  // Timer Group0 Watch dog reset digital core
    case 8:  Serial.print("TG1WDT_SYS_RESET - сброс по 1-му сторожевому таймеру"); break;  // Timer Group1 Watch dog reset digital core
    case 9:  Serial.print("RTCWDT_SYS_RESET - сброс ядра по RTC Watchdog"); break;         // RTC Watch dog Reset digital core
    case 10: Serial.print("INTRUSION_RESET - проверка перезагрузки"); break;               // Instrusion tested to reset CPU
    case 11: Serial.print("TGWDT_CPU_RESET - сброс по аппаратному таймеру"); break;        // Time Group reset CPU
    case 12: Serial.print("SW_CPU_RESET - программный сброс процессора "); break;          // Software reset CPU
    case 13: Serial.print("RTCWDT_CPU_RESET - сброс по срабатывания таймера RTC"); break;  // RTC Watch dog Reset CPU
    case 14: Serial.print("EXT_CPU_RESET - сброс APP CPU основным процессором"); break;    // for APP CPU, reset by PRO CPU
    case 15: Serial.print("RTCWDT_BROWN_OUT_RESET - просадка напряжения"); break;          // Reset when the vdd voltage is not stable
    case 16: Serial.print("RTCWDT_RTC_RESET - сброс системы и модуля RTC"); break;         // RTC Watch dog reset digital core and rtc module
    default: Serial.print("NO_MEAN - неучтенный сброс процессора");
  }
}

void PrintResetReason() 
{
  // https://docs.espressif.com/projects/arduino-esp32/en/latest/api/reset_reason.html
  // Author:  Evandro Luis Copercini - 2017
  esp_reset_reason_t reason = esp_reset_reason();
  switch (reason) 
  {
  case ESP_RST_UNKNOWN:
    Serial.println("Причину сброса выяснить не удалось");
    break;
  case ESP_RST_POWERON:
    Serial.println("Сброс после подачи питания (power-on event)");
    break;
  case ESP_RST_EXT:
    Serial.println("Сброс от внешнего вывода (неприменимо для ESP32)");
    break;
  case ESP_RST_SW:
    Serial.println("Программный сброс от вызова esp_restart");
    break;
  case ESP_RST_PANIC:
    Serial.println("Программный сброс из-за сбоя ПО (exception/panic)");
    break;
  case ESP_RST_INT_WDT:
    Serial.println("Сброс из-за прерывания от сторожевого таймера (interrupt watchdog)");
    break;
  case ESP_RST_TASK_WDT:
    Serial.println("Сброс из задачи сторожевого таймера (task watchdog)");
    break;
  case ESP_RST_WDT:
    Serial.println("Сброс из других сторожевых таймеров");
    break;
  case ESP_RST_DEEPSLEEP:
    Serial.println("Сброс после выхода из режима deep sleep");
    break;
  case ESP_RST_BROWNOUT:
    Serial.println("Сброс по просадке питания (brownout reset)");
    break;
  case ESP_RST_SDIO:
    Serial.println("Сброс через SDIO");
    break;
  case ESP_RST_USB:
    Serial.println("ESP_RST_USB");
    break;
  case ESP_RST_JTAG:
    Serial.println("ESP_RST_JTAG");
    break;
  case ESP_RST_EFUSE:
    Serial.println("ESP_RST_EFUSE");
    break;
  case ESP_RST_PWR_GLITCH:
    Serial.println("ESP_RST_PWR_GLITCH");
    break;
  case ESP_RST_CPU_LOCKUP:
    Serial.println("ESP_RST_CPU_LOCKUP");
    break;
  }
  print_reset_reason(rtc_get_reset_reason(0)); 
}

/*
  Example Serial Log:
  ====================

rst:0x10 (RTCWDT_RTC_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
configsip: 0, SPIWP:0x00
clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
mode:DIO, clock div:1
load:0x3fff0008,len:8
load:0x3fff0010,len:160
load:0x40078000,len:10632
load:0x40080000,len:252
entry 0x40080034
CPU0 reset reason:
RTCWDT_RTC_RESET
RTC Watch dog reset digital core and rtc module
CPU1 reset reason:
EXT_CPU_RESET
for APP CPU, reset by PRO CPU
Going to sleep
ets Jun  8 2016 00:22:57

rst:0x5 (DEEPSLEEP_RESET),boot:0x13 (SPI_FAST_FLASH_BOOT)
configsip: 0, SPIWP:0x00
clk_drv:0x00,q_drv:0x00,d_drv:0x00,cs0_drv:0x00,hd_drv:0x00,wp_drv:0x00
mode:DIO, clock div:1
load:0x3fff0008,len:8
load:0x3fff0010,len:160
load:0x40078000,len:10632
load:0x40080000,len:252
entry 0x40080034
CPU0 reset reason:
DEEPSLEEP_RESET
Deep Sleep reset digital core
CPU1 reset reason:
EXT_CPU_RESET
for APP CPU, reset by PRO CPU
Going to sleep
ets Jun  8 2016 00:22:57
*/

