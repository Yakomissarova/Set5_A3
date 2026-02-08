cmake_minimum_required(VERSION 3.20)
project(A3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(A3
        main.cpp
        RandomStreamGen.cpp
        HashFuncGen.cpp
        HyperLogLog.cpp
)
