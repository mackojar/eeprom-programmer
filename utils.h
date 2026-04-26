#pragma once

void setAddress(uint16_t address);
uint8_t readEEPROM(uint16_t address);
void writeEEPROM(uint16_t address, uint8_t data);
void verifyEEPROMErased();
