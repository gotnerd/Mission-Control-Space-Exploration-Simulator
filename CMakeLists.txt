# MISSION CONTROL - Space Exploration Simulator
# University of Michigan-Flint | CSC 175 | Fall 2026

cmake_minimum_required(VERSION 3.16)

# Project configuration
project(MissionControl_V2 LANGUAGES CXX)

# C++ language requirements
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Application executable
add_executable(MissionControl_V2 main.cpp)