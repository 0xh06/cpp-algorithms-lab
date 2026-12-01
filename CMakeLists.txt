cmake_minimum_required(VERSION 3.16)

project(cpp_algorithms_lab VERSION 1.0.0 LANGUAGES CXX)

add_executable(algolab src/main.cpp)
target_include_directories(algolab PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(algolab PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(algolab PRIVATE /W4 /permissive-)
else()
    target_compile_options(algolab PRIVATE -Wall -Wextra -Wpedantic)
endif()
