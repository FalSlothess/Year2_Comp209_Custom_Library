#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "Menu.h"

#define CLK 2
#define DT 3
#define SW 4

Menu menu;

void startPicking() { /* Robot start code here */ }
void stopPicking() { /* Robot stop code here */ }
void resetSystem() { /* Robot reset */ }
void pauseSystem() { /* Pause */ }
void resumeSystem() { /* Resume */ }
void homeToolHead() { /* Home */ }
void calibrateX() { }
void calibrateY() { }
void calibrateZ() { }
void autoCalibrate() { }
void lcdTest() { }
void encoderTest() { }
void motor1Test() { }
void motor2Test() { }
void motor3Test() { }
void limitSwitchTest() { }

int lastCLK;

void setup() {
  Serial.begin(9600);
  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);

  menu.begin(20,4);

  uint8_t root = menu.getRoot();
  menu.addItem(root,"Start",startPicking);
  menu.addItem(root,"Stop",stopPicking);
  menu.addItem(root,"Reset",resetSystem);
  menu.addItem(root,"Pause",pauseSystem);
  menu.addItem(root,"Resume",resumeSystem);
  menu.addItem(root,"Home Tool Head",homeToolHead);

  uint8_t debug = menu.addFolder(root,"Debug");
  uint8_t calibrate = menu.addFolder(debug,"Calibrate");
  uint8_t manualCal = menu.addFolder(calibrate,"Manual Calibrate");
  menu.addItem(manualCal,"X",calibrateX);
  menu.addItem(manualCal,"Y",calibrateY);
  menu.addItem(manualCal,"Z",calibrateZ);
  menu.addItem(calibrate,"Auto Calibrate",autoCalibrate);

  uint8_t testCode = menu.addFolder(debug,"Test Code");
  menu.addItem(testCode,"LCD Test",lcdTest);
  menu.addItem(testCode,"Encoder Test",encoderTest);
  menu.addItem(testCode,"Motor 1 Test",motor1Test);
  menu.addItem(testCode,"Motor 2 Test",motor2Test);
  menu.addItem(testCode,"Motor 3 Test",motor3Test);
  menu.addItem(testCode,"Limit Switch Test",limitSwitchTest);

  lastCLK = digitalRead(CLK);
}

void loop() {
  int currentCLK = digitalRead(CLK);
  if(currentCLK != lastCLK && currentCLK == LOW) {
    if(digitalRead(DT) != currentCLK) menu.moveDown();
    else menu.moveUp();
  }
  lastCLK = currentCLK;

  if(digitalRead(SW) == LOW) {
    menu.interact();
    delay(250);
  }
}