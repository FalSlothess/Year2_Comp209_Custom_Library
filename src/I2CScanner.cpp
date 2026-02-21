//
// Created by Summer Selway on 21/02/2026.
//
#include "I2CScanner.h"
#include <Arduino.h>

uint8_t I2CScanner::scanForLCD() {
    Wire.begin();
    for (uint8_t addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            return addr; // First device found
        }
    }
    return 0x27; // Fallback
}