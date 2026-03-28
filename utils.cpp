#include <Arduino.h>
#include "pin.h"
#include "utils.h"

void setAddress(int address) {
  shiftOut(SHIFT_DATA, SHIFT_CLK, MSBFIRST, (address >> 8));
  shiftOut(SHIFT_DATA, SHIFT_CLK, MSBFIRST, address);
  digitalWrite(SHIFT_LATCH, LOW);
  digitalWrite(SHIFT_LATCH, HIGH);
  digitalWrite(SHIFT_LATCH, LOW);
}

byte readEEPROM(int address) {
  setAddress(address);
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin += 1) {
    pinMode(pin, INPUT);
  }
  digitalWrite(PIN_CE, LOW);
  delayMicroseconds(200);

  byte data = 0;
  for (int pin = EEPROM_D7; pin >= EEPROM_D0; pin -= 1) {
    data = (data << 1) + digitalRead(pin);
  }

  digitalWrite(PIN_CE, HIGH);
  delay(10);
  return data;
}

void writeEEPROM(int address, byte data) {
  setAddress(address);
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin += 1) {
    pinMode(pin, OUTPUT);
  }
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin += 1) {
    digitalWrite(pin, data & 1);
    data = data >> 1;
  }
  digitalWrite(PIN_CE, LOW);
  delayMicroseconds(200);
  digitalWrite(PIN_CE, HIGH);
  delay(10);
}

void eraseEEPROM() {
  Serial.print("Erasing EEPROM: set 0xFF to all addresses");
  for (int address = 0; address <= 4095; address += 1) {
    writeEEPROM(address, 0xFF);
    if (address % 64 == 0) {
      Serial.print(".");
    }
  }
  Serial.println(" done");
}

void verifyEEPROMErased() {
  Serial.println("Verifying EEPROM");
  char buf[100];
  for (int address = 0; address <= 4095; address += 1) {
    byte data = readEEPROM(address);
    if (data != 0xFF) {
      sprintf(buf, "Verification failed at address %03x: expected 0xFF, got %02x", address, data);
      Serial.println(buf);
      return;
    }
  }
  Serial.println("Verification done");
}
