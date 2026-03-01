cmake_minimum_required(VERSION 3.10)
project(SecureFileX C)

set(CMAKE_C_STANDARD 99)
include_directories(include)

# Standard package finding for Raylib
find_package(raylib REQUIRED)

add_executable(SecureFileX src/main.c src/encryption.c)
target_link_libraries(SecureFileX raylib)