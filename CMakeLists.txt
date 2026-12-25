set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

cmake_minimum_required(VERSION 4.4.2)

project(ROXY)

add_subdirectory(src)

add_executable(Roxy main.cpp)

target_link_libraries(Roxy Display)
target_link_libraries(Roxy Math)
target_link_libraries(Roxy Input)

target_compile_features(Roxy PRIVATE cxx_std_20)
