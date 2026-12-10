#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <HX711.h>

HX711 scale;

LiquidCrystal_I2C lcd(0x27,20,4);

uint8_t dataPin = 3;
uint8_t clockPin = 2;

float w1, w2, previous = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(3,0);
  scale.begin(dataPin, clockPin);
  scale.set_scale(413.6000);       //  TODO you need to calibrate this yourself.
  scale.tare();
  pinMode(8, INPUT);
}

void loop() {
  //  read until stable
  w1 = scale.get_units(10);
  delay(100);
  w2 = scale.get_units();
  while (abs(w1 - w2) > 10)
  {
     w1 = w2;
     w2 = scale.get_units();
     delay(100);
  }

  lcd.setCursor(0,0);
  lcd.print("GRAMM: ");
  lcd.setCursor(0,1);
  lcd.print(w1);
  
  delay(100);
}

