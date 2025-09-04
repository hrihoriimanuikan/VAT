#include "VAT.h"

float referenceVoltage = 5.0;
float DivisionVoltage = 1.0;
float adcResolution = 1023.0;

// Максимальное количество аналоговых пинов (максимум для MEGA)
const int maxAnalogPins = 16;

int virtualAnalogInputs[maxAnalogPins];
int AnalogInputs[maxAnalogPins];
int numAnalogPins = 0;  // Будет устанавливаться функцией setAnalogPins

// Структура для хранения информации о плате
struct BoardInfo {
  const char* name;
  int numPins;
  const int* pins;
};

// Определения пинов для каждой платы
const int unoPins[] = {0, 1, 2, 3, 4, 5}; // A0-A5
const int nanoPins[] = {0, 1, 2, 3, 4, 5, 6, 7}; // A0-A7
const int duePins[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}; // A0-A11
const int esp32Pins[] = {34, 35, 36, 39, 32, 33, 25, 26, 27, 14, 12, 13};
const int megaPins[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}; // A0-A15

// Массив с информацией о поддерживаемых платах
const BoardInfo supportedBoards[] = {
  {"UNO", 6, unoPins},
  {"NANO", 8, nanoPins},
  {"DUE", 12, duePins},
  {"ESP32", 12, esp32Pins},
  {"MEGA", 16, megaPins}
};

// Макрос отладочной ошибки (можно заменить на вывод в отладочный порт)
#define DEBUG_ERROR(msg) /* ничего не делаем, можно заменить на вывод в отладку */

// Установка пользовательской платы
void setAnalogPins(const String& boardType) {
  for (const auto& board : supportedBoards) {
    if (boardType == board.name) {
      numAnalogPins = board.numPins;
      // Убедимся, что не выходим за пределы maxAnalogPins
      if (numAnalogPins > maxAnalogPins) {
          numAnalogPins = maxAnalogPins;
          DEBUG_ERROR("Board has more pins than maxAnalogPins");
      }
      for (int i = 0; i < numAnalogPins; ++i) {
        AnalogInputs[i] = board.pins[i];
      }
      return;
    }
  }
  DEBUG_ERROR("Unknown board type");
  numAnalogPins = 0;
}

void setReferenceVoltage(float newReferenceVoltage) {
  referenceVoltage = newReferenceVoltage;
}

void setDivisionVoltage(float newDivisionVoltage) {
  DivisionVoltage = newDivisionVoltage;
}

void setAdcResolution(int bits) {
  adcResolution = pow(2, bits) - 1;
}

void setVirtualAnalogPin(int pinNumber, int value) {
  if (pinNumber >= 0 && pinNumber < numAnalogPins) {
    virtualAnalogInputs[pinNumber] = value;
  }
}

// Установка пользовательских номеров пинов вручную (если не через boardType)
void setAnalogPin(int pins) {
  for (int i = 0; i < pins && i < maxAnalogPins; ++i) {
    AnalogInputs[i] = i;
  }
  numAnalogPins = pins;
}

float voltagemetr(int voltagePin) {
  updateVirtualAnalogInputs();
  return referenceVoltage / adcResolution * virtualAnalogInputs[voltagePin] * DivisionVoltage;
}

float currentmetr(int currentPin, float resistanceValue) {
  updateVirtualAnalogInputs();
  float voltage = referenceVoltage / adcResolution * virtualAnalogInputs[currentPin] * DivisionVoltage;
  return voltage / resistanceValue;
}

float resistance(int resistancePin1, int resistancePin2, float knownResistance) {
  updateVirtualAnalogInputs();
  float voltage1 = referenceVoltage / adcResolution * virtualAnalogInputs[resistancePin1] * DivisionVoltage;
  float voltage2 = referenceVoltage / adcResolution * virtualAnalogInputs[resistancePin2] * DivisionVoltage;
  float amper = voltage1 / knownResistance;
  return amper != 0 ? voltage2 / amper : 0.0;
}

void updateVirtualAnalogInputs() {
  for (int i = 0; i < numAnalogPins; ++i) {
    virtualAnalogInputs[i] = analogRead(AnalogInputs[i]);
  }
}
