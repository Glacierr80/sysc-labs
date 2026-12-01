cmake_minimum_required(VERSION 4.2)
project(Lab12_starting_files C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(Lab12_starting_files
        lab12.c
        lab12.h
        main.c
        sput.h)
