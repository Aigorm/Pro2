cmake_minimum_required(VERSION 3.10)
project(Project_2 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(CoreLogic src/lib.cpp)
target_include_directories(CoreLogic PUBLIC src)

add_executable(MainApp src/main.cpp)
target_link_libraries(MainApp CoreLogic)

add_executable(TestRunner 
    tests/test_runner.cpp 
    tests/generator.cpp 
    tests/checker.cpp
)

target_link_libraries(TestRunner CoreLogic)
target_include_directories(TestRunner PRIVATE tests)