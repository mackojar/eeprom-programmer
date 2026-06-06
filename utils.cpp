#include <Arduino.h>
#include "pin.h"
#include "utils.h"

void setAddress(uint16_t address, uint8_t mode) {
  shiftOut(SHIFT_DATA, SHIFT_CLK, MSBFIRST, mode);
  shiftOut(SHIFT_DATA, SHIFT_CLK, MSBFIRST, (address >> 8));
  shiftOut(SHIFT_DATA, SHIFT_CLK, MSBFIRST, address);
  digitalWrite(SHIFT_LATCH, LOW);
  digitalWrite(SHIFT_LATCH, HIGH);
  digitalWrite(SHIFT_LATCH, LOW);
}

uint8_t readEEPROM(uint16_t address) {
  setAddress(address, 0);
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin++) {
    pinMode(pin, INPUT);
  }
  digitalWrite(PIN_CE, LOW);
  delayMicroseconds(200);

  uint8_t data = 0;
  for (int pin = EEPROM_D7; pin >= EEPROM_D0; pin--) {
    data = (data << 1) + digitalRead(pin);
  }

  digitalWrite(PIN_CE, HIGH);
  delay(10);
  return data;
}

void writeEEPROM(uint16_t address, uint8_t data) {
  setAddress(address, 1);
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin++) {
    pinMode(pin, OUTPUT);
  }
  for (int pin = EEPROM_D0; pin <= EEPROM_D7; pin++) {
    digitalWrite(pin, data & 1);
    data = data >> 1;
  }
  digitalWrite(PIN_CE, LOW);
  delayMicroseconds(200);
  digitalWrite(PIN_CE, HIGH);
  delay(10);
}

bool verifyEEPROMErased() {
  Serial.println("Verifying EEPROM is erased...");
  uint16_t address = 0;
  uint8_t expected = 0xFF;
  while (true) {
    uint8_t actual = readEEPROM(address);
    if (expected != actual) {
      char buf[100];
      sprintf(buf, "Verification failed at address %04x: expected %02x, got %02x", address, expected, actual);
      Serial.println(buf);
      return false;
    }
    if (address == 0xFFFF) {
      break;
    }
    address++;
  }
  Serial.println("Verification done");
  return true;
}
