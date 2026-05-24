#include <LCD_I2C.h>
#include <OneButton.h>

#include "Convoyeur.h"

#define MOTOR_INTERFACE_TYPE 4
#define IN_1 31
#define IN_2 33
#define IN_3 35
#define IN_4 37

int LED_PIN = 9;
static float distance = 22.0;
unsigned short luminosity = 0;
static int minVal = 1023;
static int maxVal = 0;
int readResistance;


bool clickState = false;
bool doubleClickState = false;

#define DHTPIN 7
#define DHTTYPE DHT11
#define TRIGGER_PIN 12
#define ECHO_PIN 11
LCD_I2C lcd(0x27, 16, 2);
#define PIN_INPUT 4
Convoyeur theSender(3, 2, A3, 10, 52, 48, 50);
OneButton button(PIN_INPUT, true, true);
Irrigation theIrrigation(9, 31, 33, 35, 37, 12, 11, 4, 4, 7, DHT11);
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  lcd.begin();
  lcd.backlight();
  theSender.begin();
  theIrrigation.begin();
}

void loop() {
  unsigned long currentTime = millis();
  lcdState(currentTime);
  theSender.update();
}
void lcdState(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 250;
  int distancePercent = theIrrigation, getPositionPct();
  EtatLCD etatLcd;
  switch (etatLcd) {
    case ETAT_DISTANCE:
      theIrrigation.etatDistance(ct);
      int distance = theIrrigation.getDistance();
      int luminosity = theIrrigation.getLuminosity();
      if (ct - lastTime >= rate) {
        lastTime = ct;
        //readDistance(ct);
        displayLCD("Lum: ", "Dist: ", luminosity, String(_distance), " %", " cm");
      }
      break;
    case ETAT_TEMPERATURE:
      theIrrigation.etatTemperature(ct);
      break;
    case ETAT_CALIBRATION:
      theIrrigation.etatCalibration(ct);
      displayLCD("Lum min: ", "Lum max: ", minVal, String(maxVal));
      break;
    case ETAT_VANNE:
      theIrrigation.valveState(ct);
      if (ct - lastTime >= rate) {
        lastTime = ct;
        displayLCD("Vanne: ", "Etat: ", distancePercent, , "%");
      }
      break;
  }
}
void displayInMonitor(unsigned long ct) {
  int rate = 3000;
  int distancePercent = theIrrigation, getPositionPct();
  static unsigned long lastTime = 0;
  if (ct - lastTime >= rate) {
    lastTime = ct;
    Serial.print("Lum:");
    Serial.print(luminosity);
    Serial.print(",Min:");
    Serial.print(minVal);
    Serial.print(",Max:");
    Serial.print(maxVal);
    Serial.print(",Dist:");
    Serial.print(distance);
    Serial.print(",T:");
    Serial.print(temp);
    Serial.print(",H:");
    Serial.print(hum);
    Serial.print("Van:");
    Serial.println(distancePercent);
  }
}
void displayLCD(String textLigneOne, String textLigneTwo, int valueLigneOne, String valueLigneTwo, String unitOne = "", String unitTwo = "", int decimal = 0) {

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(textLigneOne);
  lcd.print(valueLigneOne);
  lcd.print(unitOne);
  lcd.setCursor(0, 1);
  lcd.print(textLigneTwo);
  lcd.print(valueLigneTwo);
  lcd.print(unitTwo);
}
