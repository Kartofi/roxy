
add_library(Math STATIC math/Math.cpp)
add_library(Display STATIC display/Display.cpp)
add_library(Input STATIC input/Input.cpp)

target_include_directories(Math PRIVATE ../include/math/)
target_include_directories(Display PRIVATE ../include/display/)
target_include_directories(Input PRIVATE ../include/input/)


target_compile_features(Math PRIVATE cxx_std_20)
target_compile_features(Display PRIVATE cxx_std_20)
target_compile_features(Input PRIVATE cxx_std_20)
