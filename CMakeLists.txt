cmake_minimum_required(VERSION 3.16)

option(DASH_CONTROL_CAN_BENCH "Isolated dashboard CAN page control" OFF)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(Right-Side-Cluster-ESP32-S3)
