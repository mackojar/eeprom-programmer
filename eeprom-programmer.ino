#include <avr/pgmspace.h>
#include "pin.h"
#include "utils.h"

#include "game1.h"
#include "game2.h"
#include "game3.h"

// QH -> A15
// D13 -> baza tranzystora albo PIN CE

void printContents(uint16_t offset = 0) {
  Serial.print("Reading EEPROM, first 256 bytes, offset 0x");
  Serial.println(offset, HEX);

  for (uint16_t base = 0; base <= 255; base += 16) {
    uint8_t data[16];
    for (uint16_t base_offset = 0; base_offset <= 15; base_offset++) {
      data[base_offset] = readEEPROM(offset + base + base_offset);
    }

    char buf[80];
    sprintf(buf, "%04x:  %02x %02x %02x %02x %02x %02x %02x %02x   %02x %02x %02x %02x %02x %02x %02x %02x",
            base, data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7],
            data[8], data[9], data[10], data[11], data[12], data[13], data[14], data[15]);

    Serial.println(buf);
  }
}

void programEEPROM(const uint8_t *data, size_t data_size, uint16_t offset) {
  Serial.print("Programming EEPROM: ");
  Serial.print("Offset: 0x");
  Serial.print(offset, HEX);
  Serial.print(", Size: ");
  Serial.println(data_size);  
  setAddress(offset, 1);
  delay(500);
  for (uint16_t address = 0; address < data_size; address++) { 
    uint8_t val = pgm_read_byte(&data[address]);
    writeEEPROM(offset + address, val);
    if (address % 64 == 0) {
      Serial.print(".");
    }
  }
  setAddress(offset, 0);
  delay(500);
  Serial.println(" done");
}

bool verifyEEPROMProgrammed(const uint8_t *data, size_t data_size, uint16_t offset) {
  Serial.print("Verifying EEPROM: ");
  Serial.println(data_size);
  printContents(offset);
  char buf[100];
  uint16_t address = 0;
  for (uint16_t address = 0; address < data_size ; address++) { 
    uint8_t expected = pgm_read_byte(&data[address]);
    uint8_t actual = readEEPROM(offset + address);
    if (expected != actual) {
      sprintf(buf, "Verification failed at address %04x: expected %02x, got %02x", address, expected, actual);
      Serial.println(buf);
      return false;
    }
  }
  Serial.println("Verification successful");
  return true;
}

void program(const uint8_t *data, size_t data_size, uint16_t offset) {
  int counter = 0;
  do {
    if (counter > 15) {
      Serial.println("Too many attempts to program EEPROM, giving up");
      return;
    }
    programEEPROM(data, data_size, offset);
  } while (!verifyEEPROMProgrammed(data, data_size, offset));
}

void setup() {
  Serial.begin(9600);
  pinMode(SHIFT_DATA, OUTPUT);
  pinMode(SHIFT_CLK, OUTPUT);
  pinMode(SHIFT_LATCH, OUTPUT);
  pinMode(PIN_CE, OUTPUT);
  digitalWrite(PIN_CE, HIGH);
  delay(10);

  if (!verifyEEPROMErased()) {
    Serial.println("EEPROM is not erased! Please erase it before programming.");
    return;
  }

  program(game1, sizeof(game1), 0x0000);
  program(game2, sizeof(game2), 0x1000);
  program(game3, sizeof(game3), 0x2000);
 
}

void loop() {
  // setAddress(0, 0);
  // Serial.println("Flag set to 0, ");
  // delay(5000);
  // setAddress(0, 1);
  // Serial.println("Flag set to 1, ");
  // delay(5000);
}
