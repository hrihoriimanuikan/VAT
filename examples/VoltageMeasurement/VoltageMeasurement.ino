#include <VAT.h>

void setup() {
  Serial.begin(9600);
  // Выберите вашу плату: UNO, NANO, DUE, ESP32, MEGA
  setAnalogPins("NANO");

  // Установите разрешение АЦП в битах. Например, для 12-битного АЦП (для Arduino Due):
  // setAdcResolution(12);
}

void loop() {
  float voltage = voltagemetr(0); // Измерить напряжение на A0
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");
  delay(1000);
}
