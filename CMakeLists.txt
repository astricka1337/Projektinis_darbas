cmake_minimum_required(VERSION 4.2)
project(Projektinis_darbas)

set(CMAKE_CXX_STANDARD 20)

add_executable(Projektinis_darbas main.cpp)
file(COPY knygos.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})