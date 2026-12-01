cmake_minimum_required(VERSION 4.2)
project(lab10 C)

set(CMAKE_C_STANDARD 11)

include_directories(.)
include_directories(lab10)

add_executable(lab10
        lab10.c
        lab10.h
        main.c
        sput.h)
