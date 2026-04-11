#include <avr/pgmspace.h>
//#include "data.h"
//#include "rr2.h"
#include "test-rom.h"
#include "pin.h"
#include "utils.h"

// QH -> A15
// D13 -> baza tranzystora albo PIN CE

void printContents() {
  Serial.println("Reading EEPROM, first 256 bytes:");

  for (int base = 0; base <= 255; base += 16) {
    byte data[16];
    for (int offset = 0; offset <= 15; offset += 1) {
      data[offset] = readEEPROM(base + offset);
    }

    char buf[80];
    sprintf(buf, "%03x:  %02x %02x %02x %02x %02x %02x %02x %02x   %02x %02x %02x %02x %02x %02x %02x %02x",
            base, data[0], data[1], data[2], data[3], data[4], data[5], data[6], data[7],
            data[8], data[9], data[10], data[11], data[12], data[13], data[14], data[15]);

    Serial.println(buf);
  }
}

void programEEPROM() {
  Serial.print("Programming EEPROM: ");
  Serial.println(sizeof(data));
//  char buf[80];
  for (int address = 0; address < sizeof(data); address += 1) { 
    uint8_t val = pgm_read_byte(&data[address]);
//    sprintf(buf, "Write %02x into %d", val, address);
//    Serial.println(buf);
    writeEEPROM(address, val);
    if (address % 64 == 0) {
      Serial.print(".");
    }
  }
  Serial.println(" done");
}

void verifyEEPROMProgrammed() {
  Serial.print("Verifying EEPROM: ");
  Serial.println(sizeof(data));
  char buf[100];
  for (int address = 0; address < sizeof(data); address += 1) { 
    uint8_t expected = pgm_read_byte(&data[address]);
    uint8_t actual = readEEPROM(address);
    if (expected != actual) {
      sprintf(buf, "Verification failed at address %03x: expected %02x, got %02x", address, expected, actual);
      Serial.println(buf);
      return;
    }
  }
  for (int address = 0xFFC; address < 0x1000; address += 1) { 
    uint8_t actual = readEEPROM(address);
    sprintf(buf, "Last 4 bytes: address %03x: %02x", address, actual);
    Serial.println(buf);
  }
  Serial.println("Verification successful");
}


void setup() {
  Serial.begin(9600);
  pinMode(SHIFT_DATA, OUTPUT);
  pinMode(SHIFT_CLK, OUTPUT);
  pinMode(SHIFT_LATCH, OUTPUT);
  pinMode(PIN_CE, OUTPUT);
  digitalWrite(PIN_CE, HIGH);
  delay(10);

  verifyEEPROMErased();

  programEEPROM();

  printContents();
  verifyEEPROMProgrammed();
  
}


void loop() {
  // put your main code here, to run repeatedly:

}
