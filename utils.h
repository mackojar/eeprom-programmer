#pragma once

void setAddress(int address);
byte readEEPROM(int address);
void writeEEPROM(int address, byte data);
void eraseEEPROM();
void verifyEEPROMErased();
