cmake_minimum_required(VERSION 3.10)

project(NumberSystemConverter VERSION 1.0)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(NumberSystemConverter main.cpp)

install(TARGETS NumberSystemConverter DESTINATION bin)
install(FILES main.cpp DESTINATION src)
