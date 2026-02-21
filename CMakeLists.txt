cmake_minimum_required(VERSION 4.1)
project(I2C_LCD_Library)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

add_executable(I2C_LCD_Library
        src/Menu.cpp
        src/Menu.h
        src/MenuNode.h
        src/I2CScanner.h
        src/I2CScanner.cpp
        examples/ColonyRobotMenu/ColonyRobotMenu.ino)
