#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "secrets.h"
#include "bot_logic.h"

// ================= HARDWARE =================

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// DS18B20
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// pH Sensor (ADC ESP32)
#define PH_PIN 34   // ADC input only (AMAN)

// ================= VARIABEL GLOBAL =================
float sharedPH = 0.0;
float sharedTemp = -999.0;
bool ds18b20Connected = false;

// === KALIBRASI pH ===
float ph_offset = 21.34;   // sesuaikan saat kalibrasi

// WiFi & Telegram
WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);
unsigned long lastTimeBotRan = 0;

// ================= TASK SENSOR =================
void taskSensorCode(void *parameter) {
  for (;;) {

    // ===== BACA SUHU =====
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);

    if (t > -50 && t < 125) {
      sharedTemp = t;
      ds18b20Connected = true;
    } else {
      sharedTemp = -999.0;
      ds18b20Connected = false;
    }

    // ===== BACA pH (ADC ESP32) =====
    long sum = 0;
    for (int i = 0; i < 10; i++) {
      sum += analogRead(PH_PIN);
      delay(20);
    }

    float adcAvg = sum / 10.0;
    float voltage = adcAvg * (3.3 / 4095.0);   // ESP32 ADC
    sharedPH = -5.70 * voltage + ph_offset;

    // ===== UPDATE LCD =====
    lcd.setCursor(0, 0);
    lcd.print("pH = ");
    if (sharedPH > 0 && sharedPH <= 14) {
      lcd.print(sharedPH, 2);
      lcd.print("   ");
    } else {
      lcd.print("--.-- ");
    }

    lcd.setCursor(0, 1);
    lcd.print("Suhu = ");
    if (ds18b20Connected) {
      lcd.print(sharedTemp, 1);
      lcd.write(223);
      lcd.print("C ");
    } else {
      lcd.print("Err  ");
    }

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // ADC config ESP32
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  // LCD init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Monitoring pH");
  lcd.setCursor(0, 1);
  lcd.print("& Suhu Air");
  delay(1500);
  lcd.clear();

  // Sensor suhu
  sensors.begin();

  // WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  client.setInsecure();

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  // Task sensor (Core 1)
  xTaskCreatePinnedToCore(
    taskSensorCode,
    "SensorTask",
    4096,
    NULL,
    1,
    NULL,
    1
  );
}

// ================= LOOP (TELEGRAM) =================
void loop() {
  if (millis() - lastTimeBotRan > 1000) {
    int n = bot.getUpdates(bot.last_message_received + 1);
    while (n) {
      handleNewMessages(n, bot);
      n = bot.getUpdates(bot.last_message_received + 1);
    }
    lastTimeBotRan = millis();
  }
}
