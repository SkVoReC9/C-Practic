cmake_minimum_required(VERSION 4.0)
project(Process_read_memory)

set(CMAKE_CXX_STANDARD 20)

add_executable(my_daemon main.cpp
        classes/Template_Class.cpp
        classes/Template_Class.h
        classes/Complex_Number.cpp
        classes/Complex_Number.h
        ProcessFunctions.h)
