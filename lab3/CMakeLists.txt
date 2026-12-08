cmake_minimum_required(VERSION 3.20)
project(Lab3 LANGUAGES CXX)

find_package(Threads REQUIRED)
add_executable(lab3 main.cpp)
target_compile_features(lab3 PRIVATE cxx_std_17)
target_link_libraries(lab3 PRIVATE Threads::Threads)
