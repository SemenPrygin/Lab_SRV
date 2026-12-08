cmake_minimum_required(VERSION 3.20)
project(Lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Threads REQUIRED)

add_executable(lab2 main.cpp)
target_link_libraries(lab2 PRIVATE Threads::Threads)

add_executable(lab2_no_mutex main.cpp)
target_compile_definitions(lab2_no_mutex PRIVATE WITHOUT_MUTEX)
target_link_libraries(lab2_no_mutex PRIVATE Threads::Threads)
