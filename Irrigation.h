#pragma once

// Mettre l'enum avant les includes
// Utiliser comme ceci ConvState::MARCHE, ConvState::ARRET...
enum class IrrigationState { FERME,
                             OUVERT,
                             OUVERTURE,
                             FERMETURE,
                             ARRET };
enum class EtatLCD { ETAT_DISTANCE,
               ETAT_CALIBRATION,
               ETAT_TEMPERATURE,
               ETAT_VANNE,
};
EtatLCD etatLcd = EtatLCD::ETAT_VANNE;

#include <OneButton.h>
#include <HCSR04.h>
#include <AccelStepper.h>
#include <DHT.h>


class Irrigation {
public:
  Irrigation(int ledPin, int pin1, int pin2, int pin3, int pin4, byte theTrigger, byte theEcho, byte theButton, byte motorType);

  // Retourne vrai si le moteur est en fonction
  bool estEnFonction();
  void begin();
  // Met à jour les états du convoyeur
  void update();
  int getPosition();     // Done
  int getPositionPct();  //Done
  void setClosedOpenedPos(int closed, int opened);
  int setDistance(int &dist);
  int getDistance();
  void setBtnClickFlag(bool &clickFlag);
  int isMoving();
  int getCurrentState();
  void etatFermeture();  //Done
  void etatOuverture();  //Done
  void etatOuvert();     //DOne
  void etatFerme();
  void etatArret();
  void blinkingTask();
  void readDHTValue();
  void calibration();
  void transitionValveState();
  void etatTemperature(unsigned long ct);
  void etatDistance(unsigned long ct);
  void etatCalibration(unsigned long ct);
  void distanceForMotorState(unsigned long ct);
  void valveState(unsigned long ct);
  float getHumidity();
  float getTemperature();
  bool resistanceValue(unsigned long ct);
  void transitionValveState(unsigned long ct);

private:
  unsigned long _currentTime = 0;
  int _maxLevel = 25;
  int _minLevel = 20;
  int _moteur_pin_1 = 0;
  int _moteur_pin_2 = 0;
  int _moteur_pin_3 = 0;
  int _moteur_pin_4 = 0;
  int _motorOpening = 2038;
  int _motorClosing = 0;
  int _ledPin = 0;
  int _distance = 0;
  int _humidity = 0.0;
  int _temperature = 0.0;
  bool _ledStatePin = false;
  IrrigationState _state = IrrigationState::FERMETURE;
  AccelStepper _myStepper;
  OneButton _button;
  HCSR04 _distanceOfSound;
  DHT _dht;
  bool _click = false;
  bool _doubleClick = false;
};