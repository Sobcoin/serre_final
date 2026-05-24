#include "Irrigation.h"

Irrigation(int ledPin, int pin1, int pin2, int pin3, int pin4, byte theTrigger, byte theEcho, byte theButton, byte motorType, byte pinOfDht, byte typeOfDht)
  : _button(theButton), _distanceOfSound(theTrigger, theEcho), _dht(pinOfDht, typeOfDht), _myStepper(motorType, pin1, pin3, pin2, pin4);){
  _ledPin = ledPin;
  _pin1 = pin1;
  _pin2 = pin2;
  _pin3 = pin3;
  _pin4 = pin4;
}
void Irrigation::begin() {
  pinMode(_ledPin, OUTPUT);
  _myStepper.setMaxSpeed(500);      // Vitesse max en pas/seconde
  _myStepper.setAcceleration(100);  // Accélération en pas/seconde²
  _myStepper.setSpeed(200);         // Vitesse constante en pas/seconde
  _myStepper.setCurrentPosition(_motorOpening);
  _dht.begin();
  _button.attachClick(click);
  _button.attachDoubleClick(doubleClick);
}

int Irrigation::getPosition() {
  return _myStepper.currentPosition();
}
int Irrigation::getDistance() {
  return _distance;
}
void Irrigation::setClosedOpenedPos(int closed, int opened) {
  _motorClosing = closed;
  _motorOpening = opened;
}
void Irrigation::setDistance(int &dist) {
  static unsigned long lastTime = 0;
  int rate = 250;
  if (ct - lastTime >= rate) {
    lastTime = ct;
    _distance = dist;
  }
  return _distance;
}
void Irrigation::click() {
  _click = true;
}
void Irrigation::doubleClick() {
  _doubleClick = true;
}
int Irrigation::getPositionPct() {
  int minPourcent = 0;
  int minPourcent = 100;
  return map(_myStepper.currentPosition(), _motorClosing, _motorOpening, minPourcent, maxPourcent);
}
void Irrigation::distanceForMotorState(unsigned long ct) {
  static unsigned long lastTime = 0;
  int rate = 200;
  if (ct - lastTime >= rate) {
    if (_distance < _minLevel && _state != OUVERT) {
      _state = OUVERTURE;
    } else if (_distance > _maxLevel && _state != FERME) {
      _state = FERMETURE;
    }
  }
}
int Irrigation::getCurrentState() {
  return _state;
}
int Irrigation::getTemperature() {
  return _temperature;
}
int Irrigation::getHumidity() {
  return _humidity;
}
void Irrigation::transitionValveState(unsigned long ct) {
  static unsigned long lastTime = 0;
  int rate = 200;
  if (ct - lastTime >= rate) {
    if (etatLcd != EtatLCD::ETAT_VANNE) {
      if (_distance < _minLevel && _state != OUVERT) {
        etatLcd = ETAT_VANNE;
        _state = OUVERTURE;
      } else if (_distance > _maxLevel && _state != FERME) {
        etatLcd = EtatLCD::ETAT_VANNE;
        _state = FERMETURE;
      }
    }
  }
}
void Irrigation::readDHTValue(unsigned long ct) {
  static unsigned long lastTime = 0;
  int rate = 5000;
  if (ct - lastTime >= rate) {
    lastTime = ct;
    _humidity = dht.readHumidity();
    _temperature = dht.readTemperature();
  }
}
void Irrigation::blinkingTask(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 50;
  if (ct - lastTime >= rate) {
    lastTime = ct;
    ledStatePin = !ledStatePin;
    digitalWrite(_led_Pin, ledStatePin);
  }
}

void Irrigation::etatDistance(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 250;
  static bool firstTime = true;
  if (firstTime) {
    firstTime = false;
    digitalWrite(_ledPin, LOW);
  }

  if (clickState) {
    clickState = false;
    etatLcd = ETAT_VANNE;
    firstTime = true;
  }
  if (_doubleClick) {
    _doubleClick = false;
    etatLcd = ETAT_CALIBRATION;
    firstTime = true;
  }
  transitionValveState(ct);
}

void Irrigation::etatOuverture(unsigned long ct) {
  Irrigation::blinkingTask(ct);
  static unsigned long lastTime = 0;
  static bool firstTime = true;
  const int rate = 250;
  if (firstTime) {
    firstTime = false;
    _myStepper.moveTo(raceDistance);
  }
  _myStepper.run();
  if (_myStepper.distanceToGo() == 0 && raceDistance == motorOpening) {
    _state = OUVERT;
    firstTime = true;
  }
  if (_click) {
    _click = false;
    _state = ARRET;
    firstTime = true;
  }
}

void Irrigation::calibration(int light) {
  if (light < _minVal) {
    _minVal = light;
  }
  if (light > _maxVal) {
    _maxVal = light;
  }
}

bool Irrigation::resistanceValue(unsigned long ct) {
  static unsigned long lastTime = 0;
  int rate = 1000;
  int rateLight = 30;
  bool lightState = false;
  if (ct - lastTime >= rate) {
    lastTime = ct;
    luminosity = map(readResistance, _minVal, _maxVal, 0, 100);
    if (luminosity < rateLight) {
      lightState = true;
    } else {
      lightState = false;
    }
  }
  return lightState;
}

void Irrigation::etatCalibration(unsigned long ct) {
  static unsigned long lastTime = 0;
  static bool firstTime = true;
  const int rate = 250;
  if (firstTime) {
    firstTime = false;
    _minVal = 1023;
    _maxVal = 0;
  }
  if (ct - lastTime >= rate) {
    lastTime = ct;
    calibration(readResistance);
  }
  if (click) {
    click = false;
    etatLcd = ETAT_TEMPERATURE;
    firstTime = true;
  }
  transitionValveState(ct);
}

void Irrigation::etatFerme(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 250;
  digitalWrite(LED_PIN, LOW);

  if (_click) {
    _click = false;
    etatLcd = ETAT_TEMPERATURE;
    return;
  }
  Irrigation::distanceForMotorState(ct);
}

void Irrigation::etatArret(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 250;
  digitalWrite(LED_PIN, LOW);
  if (_click) {
    _click = false;
    _state = ETAT_OUVERTURE;
  }
}
void Irrigation::etatFermeture(unsigned long ct, int raceDistance) {
  blinkingTask(ct);
  static bool firstTime = true;
  if (firstTime) {
    firstTime = false;
    _myStepper.moveTo(raceDistance);
  }
  _myStepper.run();
  if (myStepper.distanceToGo() == 0) {
    if (raceDistance == motorClosing) {
      _state = ETAT_FERME;
      firstTime = true;
    }
  }
  if (_click) {
    _click = false;
    _state = ETAT_ARRET;
    firstTime = true;
  }
}

void etatOuvert(unsigned long ct) {
  static unsigned long lastTime = 0;
  const int rate = 250;
  digitalWrite(LED_PIN, LOW);
  if (_click) {
    _click = false;
    etatLcd = ETAT_TEMPERATURE;
    return;
  }
  Irrigation::distanceForMotorState(ct);
}
void valveState(unsigned long ct) {
  static bool firstTime = true;
  if (firstTime) {
    firstTime = false;
    if (_distance < _minLevel && _state != OUVERT) {
      _state = OUVERTURE;
    } else if (_distance > _maxLevel && _state != FERME) {
      _state = FERMETURE;
    }
  }
}
int Irrigation::update() {
  _currentTime = millis();
  button.tick();
  readResistance = analogRead(A0);
  Irrigation::setDistance(_distanceOfSound.dist());
  bool light = resistanceValue(currentTime);
  ledState(light);
  displayInMonitor(currentTime);
  switch (_state) {
    case OUVERTURE:
      etatOuverture(ct, motorOpening);
      break;
    case FERMETURE:
      etatFermeture(ct, motorClosing);
      break;
    case OUVERT:
      etatOuvert(ct);
      break;
    case FERME:
      etatFerme(ct);
      break;
    case ARRET:
      etatArret(ct);
      break;
  }
}
