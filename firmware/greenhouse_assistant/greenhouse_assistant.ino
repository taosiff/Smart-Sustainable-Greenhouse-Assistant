/*
 * Smart Sustainable Greenhouse Assistant
 * CSE461 — BRAC University, Group 02, Section 07
 *
 * ESP8266 + DHT11 + soil moisture + light sensor
 * Controls pump, fan, and light via relays; Blynk + I2C LCD
 */

#include "config.h"

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;

#define DHTPIN D3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define SOIL_PIN D4
#define RELAY_PUMP D5
#define RELAY_FAN D6
#define RELAY_LIGHT D7

float temp, hum;
int soilState;
int lightValue;

bool autoMode = true;
bool manualPump = false;
bool manualFan = false;
bool manualLight = false;

float tempThreshold = 30;
int lightThreshold = 30;  // %

BlynkTimer timer;

void readSensors() {
  temp = dht.readTemperature();
  hum = dht.readHumidity();
  soilState = digitalRead(SOIL_PIN);

  lightValue = analogRead(A0);
  lightValue = map(lightValue, 0, 1023, 0, 100);
  if (lightValue > 100) lightValue = 100;
}

void controlSystem() {
  if (autoMode) {
    // Relay active-low: LOW = ON
    digitalWrite(RELAY_PUMP, soilState == HIGH ? LOW : HIGH);   // HIGH soil = dry
    digitalWrite(RELAY_FAN, temp > tempThreshold ? LOW : HIGH);
    digitalWrite(RELAY_LIGHT, lightValue < lightThreshold ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PUMP, manualPump ? LOW : HIGH);
    digitalWrite(RELAY_FAN, manualFan ? LOW : HIGH);
    digitalWrite(RELAY_LIGHT, manualLight ? LOW : HIGH);
  }
}

void updateLCD() {
  readSensors();
  controlSystem();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.write(223);  // degree symbol
  lcd.print("C ");
  lcd.print("H:");
  lcd.print(hum, 0);
  lcd.print("% ");

  lcd.setCursor(0, 1);
  lcd.print("S:");
  lcd.print(soilState == HIGH ? "DRY " : "WET ");
  lcd.print("   L:");
  lcd.print(lightValue);
  lcd.print("% ");
}

void sendToBlynk() {
  readSensors();
  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, lightValue);
  Blynk.virtualWrite(V7, soilState);
}

BLYNK_WRITE(V6) { autoMode = param.asInt(); }
BLYNK_WRITE(V3) { manualPump = param.asInt(); }
BLYNK_WRITE(V4) { manualFan = param.asInt(); }
BLYNK_WRITE(V5) { manualLight = param.asInt(); }

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_LIGHT, OUTPUT);

  digitalWrite(RELAY_PUMP, HIGH);
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(RELAY_LIGHT, HIGH);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1500L, updateLCD);
  timer.setInterval(15000L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();
}
