cmake_minimum_required(VERSION 4.2)
project(Lab09 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Lab09
        lab09.c
        lab09.h
        main.c
        sput.h)
