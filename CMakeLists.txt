cmake_minimum_required(VERSION 3.16)

option(DASH_CONTROL_LCD_21 "Waveshare 2.1 inch ST7701 profile" OFF)
option(DASH_CONTROL_CST820 "Use CST820 touch instead of GT911" OFF)
option(DASH_CONTROL_CAN_BENCH "Isolated dashboard CAN page control" OFF)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(Right-Side-Cluster-ESP32-S3)
