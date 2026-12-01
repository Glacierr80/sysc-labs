cmake_minimum_required(VERSION 4.2)
project(Lab11 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Lab11
        lab11.c
        lab11.h
        main.c
        sput.h)
