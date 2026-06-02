#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <LiquidCrystal.h>
#include <WiFi.h>
#include <time.h>

const char* ssid = "MTS_Router_283705-9528";
const char* password = "88398532"; 

const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 3 * 3600;
const int   daylightOffset_sec = 0; 

const int mq135Pin = 34;

Adafruit_AHTX0 aht;

const int rs = 19, en = 23, d4 = 18, d5 = 17, d6 = 16, d7 = 15;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  Serial.begin(115200);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Starting...");

  if (!aht.begin()) {
    Serial.println("AHT sensor not found!");
    lcd.setCursor(0, 1);
    lcd.print("AHT Error!");
    while (1) delay(10);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connect...");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    lcd.clear();
    lcd.print("WiFi Connected!");
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  } else {
    lcd.clear();
    lcd.print("WiFi Failed :(");
  }

  delay(2000);
  lcd.clear();
}

void loop() {

  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp);

  int mq135Value = analogRead(mq135Pin);

  struct tm timeinfo;
  char timeStr[6] = "--:--";
  if (getLocalTime(&timeinfo)) {
    strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
  }

  lcd.setCursor(0, 0);
  lcd.print(timeStr);
  lcd.print(" ");
  lcd.print(temp.temperature, 1);
  lcd.print("C ");
  lcd.print(humidity.relative_humidity, 0);
  lcd.print("%  ");

  lcd.setCursor(0, 1);
  lcd.print("Air Qual: ");
  lcd.print(mq135Value);
  lcd.print("   ");

  Serial.printf("Time: %s | Temp: %.1f C | Hum: %.0f %% | Air: %d\n", 
                timeStr, temp.temperature, humidity.relative_humidity, mq135Value);

  delay(2000);
}
