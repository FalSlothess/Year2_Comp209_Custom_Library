//
// Created by Summer Selway on 21/02/2026.
//

#include "Menu.h"


Menu::Menu() : nodeCount(0), currentFolder(0), selectedIndex(0), scrollOffset(0), lcd(0x27, 20, 4), visibleRows(4), cols(20) {
    // Initialize root node
    nodes[0] = {"ROOT", NODE_FOLDER, nullptr, 0xFF, 0xFF, 0xFF, 0, false};
    nodeCount = 1;
}

void Menu::begin(uint8_t colCount, uint8_t rowCount) {
    cols = colCount;
    visibleRows = rowCount;
    lcdAddress = I2CScanner::scanForLCD();
    lcd = LiquidCrystal_I2C(lcdAddress, cols, visibleRows);
    lcd.init();
    lcd.backlight();
    render();
}

uint8_t Menu::getRoot() { return 0; }

uint8_t Menu::addFolder(uint8_t parent, const char* name) {
    if (nodeCount >= MAX_NODES) return 0xFF;
    uint8_t idx = nodeCount++;
    nodes[idx] = {name, NODE_FOLDER, nullptr, parent, 0xFF, 0xFF, 0, false};
    MenuNode& parentNode = nodes[parent];
    if (parentNode.firstChild == 0xFF) parentNode.firstChild = idx;
    else {
        uint8_t sib = parentNode.firstChild;
        while (nodes[sib].nextSibling != 0xFF) sib = nodes[sib].nextSibling;
        nodes[sib].nextSibling = idx;
    }
    parentNode.childCount++;
    return idx;
}

uint8_t Menu::addItem(uint8_t parent, const char* name, MenuCallback cb, const char* statusMessage) {
    if (nodeCount >= MAX_NODES) return 0xFF;
    uint8_t idx = nodeCount++;
    nodes[idx] = {name, NODE_ITEM, cb, parent, 0xFF, 0xFF, 0, false};
    MenuNode& parentNode = nodes[parent];
    if (parentNode.firstChild == 0xFF) parentNode.firstChild = idx;
    else {
        uint8_t sib = parentNode.firstChild;
        while (nodes[sib].nextSibling != 0xFF) sib = nodes[sib].nextSibling;
        nodes[sib].nextSibling = idx;
    }
    parentNode.childCount++;
    return idx;
}

void Menu::renderRow(uint8_t rowIndex, uint8_t nodeIndex) {
    lcd.setCursor(0, rowIndex);
    if (rowIndex + scrollOffset == selectedIndex) lcd.print(">");
    else lcd.print(" ");
    lcd.print(nodes[nodeIndex].name);
}

uint8_t Menu::getVisibleChildCount() {
    uint8_t count = nodes[currentFolder].childCount;
    if (nodes[currentFolder].type != NODE_FOLDER || nodes[currentFolder].parentIndex == 0xFF) return count;
    return count + 1; // Include virtual Back
}

void Menu::render() {
    lcd.clear();
    uint8_t childIdx = nodes[currentFolder].firstChild;

    // Skip children that are above the scrollOffset
    for (uint8_t skip = 0; skip < scrollOffset && childIdx != 0xFF; skip++) {
        childIdx = nodes[childIdx].nextSibling;
    }

    // Draw visible rows
    for (uint8_t row = 0; row < visibleRows && childIdx != 0xFF; row++) {
        renderRow(row, childIdx);
        childIdx = nodes[childIdx].nextSibling;
    }

    // Optional: Draw "Back" as last row if folder has parent
    if (nodes[currentFolder].parentIndex != 0xFF) {
        if (scrollOffset + visibleRows - 1 == visibleRows - 1) {
            lcd.setCursor(0, visibleRows - 1);
            if (selectedIndex == getVisibleChildCount() - 1) lcd.print(">");
            else lcd.print(" ");
            lcd.print("Back");
        }
    }
}

void Menu::drawStatus(const char* message, uint16_t duration) {
    lcd.clear();
    lcd.setCursor((cols - strlen(message)) / 2, visibleRows / 2);
    lcd.print(message);
    delay(duration);
    render();
}

void Menu::moveUp() {
    if (selectedIndex > 0) {
        selectedIndex--;

        // Adjust scrollOffset if selected item is above visible window
        if (selectedIndex < scrollOffset) {
            scrollOffset = selectedIndex;
        }

        render(); // Partial redraw could be implemented here later
    }
}

void Menu::moveDown() {
    uint8_t maxItems = getVisibleChildCount();
    if (selectedIndex < maxItems - 1) {
        selectedIndex++;

        // Adjust scrollOffset if selected item is below visible window
        if (selectedIndex >= scrollOffset + visibleRows) {
            scrollOffset = selectedIndex - visibleRows + 1;
        }

        render(); // Partial redraw could be implemented here later
    }
}

void Menu::goBack() {
    if (nodes[currentFolder].parentIndex != 0xFF) {
        currentFolder = nodes[currentFolder].parentIndex;
        selectedIndex = 0;
        render();
    }
}

void Menu::interact() {
    uint8_t childIdx = nodes[currentFolder].firstChild;
    for (uint8_t i = 0; i < selectedIndex; i++) {
        if (childIdx == 0xFF) break;
        childIdx = nodes[childIdx].nextSibling;
    }
    if (childIdx == 0xFF) return;
    MenuNode& node = nodes[childIdx];
    if (node.type == NODE_FOLDER) {
        currentFolder = childIdx;
        selectedIndex = 0;
        render();
    } else if (node.type == NODE_ITEM && node.callback != nullptr) {
        drawStatus(node.name, 1000); // Default 1s status, user can customize
        node.callback();
        render();
    }
}