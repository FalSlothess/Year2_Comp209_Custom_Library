//
// Created by Summer Selway on 21/02/2026.
//

#ifndef I2C_LCD_LIBRARY_MENU_H
#define I2C_LCD_LIBRARY_MENU_H
#endif //I2C_LCD_LIBRARY_MENU_H

#pragma once
#include <LiquidCrystal_I2C.h>
#include "MenuNode.h"
#include "I2CScanner.h"

#define MAX_NODES 40

class Menu {
private:
    MenuNode nodes[MAX_NODES];
    uint8_t nodeCount;
    uint8_t currentFolder;
    uint8_t selectedIndex;
    uint8_t scrollOffset;

    uint8_t lcdAddress;
    LiquidCrystal_I2C lcd;

    uint8_t visibleRows;
    uint8_t cols;

    // Internal helpers
    void renderRow(uint8_t rowIndex, uint8_t nodeIndex);
    uint8_t getVisibleChildCount();
    void drawStatus(const char* message, uint16_t duration);

public:
    Menu();
    void begin(uint8_t cols, uint8_t rows);

    uint8_t getRoot();
    uint8_t addFolder(uint8_t parent, const char* name);
    uint8_t addItem(uint8_t parent, const char* name, MenuCallback cb, const char* statusMessage = nullptr);

    void moveUp();
    void moveDown();
    void interact();
    void goBack();

    void render();
};