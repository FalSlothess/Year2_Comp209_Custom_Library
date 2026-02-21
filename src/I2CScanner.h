//
// Created by Summer Selway on 21/02/2026.
//

#ifndef I2C_LCD_LIBRARY_I2CSCANNER_H
#define I2C_LCD_LIBRARY_I2CSCANNER_H
#include <cstdint>
#endif //I2C_LCD_LIBRARY_I2CSCANNER_H

#pragma once
#include <Wire.h>

class I2CScanner {
public:
    static uint8_t scanForLCD();
};