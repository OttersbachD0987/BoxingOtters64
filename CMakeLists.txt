cmake_minimum_required(VERSION 3.10.0)
cmake_policy(SET CMP0091 NEW)

project(BOXING_OTTERS_64 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory(BoxingOtters64Library)
add_subdirectory(BoxingOtters64Emulator)
add_subdirectory(DemoDisk)