cmake_minimum_required(VERSION 3.16)
project(Rock_Paper_Scissors LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Rock_Paper_Scissors imp/main.cpp
)