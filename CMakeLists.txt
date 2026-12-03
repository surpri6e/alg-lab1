cmake_minimum_required(VERSION 3.10.0)

project(alg-lab1)

add_executable(alg-lab1 
    src/main.cpp
    src/SessionsMonitoring.cpp
    src/Utils.cpp
)

set_property(TARGET alg-lab1 PROPERTY CXX_STANDARD 17)


