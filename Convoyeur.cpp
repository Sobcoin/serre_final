#include "Convoyeur.h"

// Initialisation de l'instance static du Convoyeur
// Pour l'instant null
Convoyeur *Convoyeur::instance = nullptr;

// TODO : Compléter le constructeur
Convoyeur::Convoyeur(byte motPin1, byte motPin2, byte manette, byte btnPin, byte aff_CLK, byte aff_DIN, byte aff_CS)
  : _button(btnPin), _u8g2(U8G2_R0, aff_CLK, aff_DIN, aff_CS, U8X8_PIN_NONE)

{

  _moteur_pin_1 = motPin1;
  _moteur_pin_2 = motPin2;
  _manette = manette;
  _btn_pin = btnPin;
}


void Convoyeur::buttonClick(void *context) {
  Convoyeur *self = static_cast<Convoyeur *>(context);
  self->_buttonPressed = true;
}

void Convoyeur::longPress(void *context) {
  Convoyeur *self = static_cast<Convoyeur *>(context);
  self->_longPress = true;
}
void Convoyeur::begin() {
  pinMode(_moteur_pin_1, OUTPUT);
  pinMode(_moteur_pin_2, OUTPUT);
  _u8g2.begin();
  _u8g2.setFont(u8g2_font_4x6_tr);
  _button.attachClick(buttonClick, this);
  _button.attachLongPressStart(longPress, this);
}

void Convoyeur::update() {
  _button.tick();
  _currentTime = millis();
  _manetteValue = analogRead(_manette);
  switch (_state) {
    case ConvState::INACTIF:
      inactifState();
      break;
    case ConvState::ACTIF:
      actifState();
      break;
    case ConvState::MANUEL:
      manuelState();
      break;
    case ConvState::CONSTANT:
      constantState();
      break;
  }
}


void Convoyeur::setMoteurVitesse(int vitesseOne, int vitesseTwo) {
  int seuilDemarrage = 80;
  if (vitesseOne> seuilDemarrage || vitesseTwo > seuilDemarrage) {
    analogWrite(_moteur_pin_1, vitesseOne);
    analogWrite(_moteur_pin_2, vitesseTwo);
  } else {
    analogWrite(_moteur_pin_1, vitesseOne);
    analogWrite(_moteur_pin_2, vitesseTwo);
  }
}
void Convoyeur::setAffichage(int id_symbole) {
  static unsigned long lastTime = 0;
  int rate = 100;
  static const uint8_t IMAGES[4][8] = {
    { 0b00000000,
      0b00000000,
      0b00000000,
      0b11111111,
      0b11111111,
      0b00000000,
      0b00000000,
      0b00000000 },
    { 0b00011000,
      0b00111100,
      0b00111100,
      0b00011000,
      0b00011000,
      0b00000000,
      0b00011000,
      0b00000000 },
    { 0b00111000,
      0b00111000,
      0b00111000,
      0b00111000,
      0b11111110,
      0b01111100,
      0b00111000,
      0b00010000 },
    { 0b00010000,
      0b00111000,
      0b01111100,
      0b11111110,
      0b00111000,
      0b00111000,
      0b00111000,
      0b00111000 }
  };
  if (_currentTime - lastTime >= rate) {
    lastTime = _currentTime;
    _u8g2.clearBuffer();
    _u8g2.drawBitmap(0, 0, 1, 8, IMAGES[id_symbole]);
    _u8g2.sendBuffer();
  }
}
void Convoyeur::manuelState() {
  int _delta = _manetteValue - _centerJoyStick;
  if (abs(_delta) <= _joystickDeadZone) {
    setMoteurVitesse(0, 0);
    _derniereDirection = 0;  
    _firstTime = true;       
    _state = ConvState::ACTIF;
    return;
  }
  int vitessePWM = map(abs(_delta), _joystickDeadZone, 512, 0, 255);
  vitessePWM = constrain(vitessePWM, 0, 255);
  int directionActuelle = (_delta > 0) ? 1 : 2;  
  if (directionActuelle != _derniereDirection) {
    _derniereDirection = directionActuelle;  
    if (directionActuelle == 1) {
      setAffichage(3);  
    } else {
      setAffichage(2);  
    }
  }

  if (directionActuelle == 1) {
    setMoteurVitesse(vitessePWM, 0);
  } else {
    setMoteurVitesse(0, vitessePWM);
  }

  if (_buttonPressed) {
    _firstTime = true;
    _buttonPressed = false;
    _state = ConvState::CONSTANT;
    _vitesseFixe = vitessePWM;
  }
  if (_longPress) {
    _firstTime = true;
    _longPress = false;
    _state = ConvState::INACTIF;
  }
}
void Convoyeur::constantState() {
  unsigned long lastTime=0;
  int rate = 100;
  if (_firstTime) {
    _firstTime = false;
    if (_currentTime - lastTime >= rate) {
      lastTime = _currentTime;
      setMoteurVitesse(_vitesseFixe, 0);
    }
  }
  if (_longPress) {
    _firstTime = true;
    _longPress = false;
    _state = ConvState::INACTIF;
  }
  if (_buttonPressed) {
    _buttonPressed = false;
    _firstTime = true;
    _state = ConvState::MANUEL;
  }
}
void Convoyeur::actifState() {
  Serial.println(_firstTime);
  if (_firstTime) {
    _firstTime = false;
    setAffichage(1);
    setMoteurVitesse(0, 0);
    Serial.println("Passage  ACTIF");
  }
  Serial.println(_manetteValue);

  if (abs(_manetteValue - _centerJoyStick) > _joystickDeadZone) {
    _firstTime = true;
    _state = ConvState::MANUEL;
  }
  if (_longPress) {
    _longPress = false;
    _firstTime = true;
    Serial.println(_firstTime);
    Serial.println("passage inactif");
    _state = ConvState::INACTIF;
  }
}
void Convoyeur::inactifState() {
  static unsigned long lastTime = 0;
  int rate = 200;
  if (_firstTime) {
    _firstTime = false;
    setAffichage(0);
    setMoteurVitesse(0, 0);
  }

  if (_currentTime - lastTime >= rate) {
    lastTime = _currentTime;
    if (_longPress) {
      _longPress = false;
      _firstTime = true;
      _state = ConvState::ACTIF;
    }
  }
}
