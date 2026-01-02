#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"


#define DHTPIN 2
#define DHTTYPE DHT11

#define FAN_RELAY 8
#define HUMIDIFIER_RELAY 9
#define BUTTON_PIN 7


#define TEMP_OPT_LOW 22
#define TEMP_OPT_HIGH 24
#define HUM_OPT_LOW 40
#define HUM_OPT_HIGH 60

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastRead = 0;
const unsigned long readInterval = 2000;

float temperature = 0;
float humidity = 0;

void setup() {
  pinMode(FAN_RELAY, OUTPUT);
  pinMode(HUMIDIFIER_RELAY, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(FAN_RELAY, HIGH);        
  digitalWrite(HUMIDIFIER_RELAY, HIGH); 

  lcd.init();
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0,0);
  lcd.print("Smart Climate");
  delay(2000);
  lcd.clear();
}

void loop() {

  
  if (millis() - lastRead >= readInterval) {
    lastRead = millis();

    humidity = dht.readHumidity();
    temperature = dht.readTemperature();

    if (!isnan(temperature) && !isnan(humidity)) {
      lcd.setCursor(0,0);
      lcd.print("T:");
      lcd.print(temperature);
      lcd.print((char)223);
      lcd.print("C   ");

      lcd.setCursor(0,1);
      lcd.print("H:");
      lcd.print(humidity);
      lcd.print("%   ");
    }
  }

  
  if (digitalRead(BUTTON_PIN) == LOW) {
    lcd.setCursor(10,1);
    lcd.print("RUN");

    executeControl();
    delay(500); // debounce
  }
}


void executeControl() {

  
  if (temperature > TEMP_OPT_HIGH) {
    digitalWrite(FAN_RELAY, LOW);  
  } else {
    digitalWrite(FAN_RELAY, HIGH); 
  }

  
  if (humidity < HUM_OPT_LOW) {
    digitalWrite(HUMIDIFIER_RELAY, LOW);
    delay(8000);                  
    digitalWrite(HUMIDIFIER_RELAY, HIGH);
  }
}
