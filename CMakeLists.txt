cmake_minimum_required(VERSION 4.1)
project(ImageManipulationAR)

set(CMAKE_CXX_STANDARD 20)

add_executable(ImageManipulationAR main.cpp
        Image.cpp
        Image.h
        Kernel.cpp
        Kernel.h
        Util.cpp
        Util.h
)
