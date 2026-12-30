cmake_minimum_required(VERSION 3.16)

project(draft-assistant LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(draft-assistant src/main.cpp)

target_compile_options(draft-assistant PRIVATE -Wall -Wextra)

target_include_directories(draft-assistant PRIVATE third_party)
