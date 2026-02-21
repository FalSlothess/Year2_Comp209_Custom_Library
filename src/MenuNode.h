//
// Created by Summer Selway on 21/02/2026.
//
#ifndef I2C_LCD_LIBRARY_MENUNODE_H
#define I2C_LCD_LIBRARY_MENUNODE_H
#include <cstdint>
#endif //I2C_LCD_LIBRARY_MENUNODE_H

#pragma once
#include <Arduino.h>

typedef void (*MenuCallback)();

enum NodeType {
    NODE_FOLDER,
    NODE_ITEM,
    NODE_BACK
};

struct MenuNode {
    const char* name;
    NodeType type;
    MenuCallback callback;
    uint8_t parentIndex;    // Index of parent node
    uint8_t firstChild;     // Index of first child node
    uint8_t nextSibling;    // Index of next sibling
    uint8_t childCount;     // Number of children

    // Internal flag for virtual Back node
    bool isBackInjected;
};