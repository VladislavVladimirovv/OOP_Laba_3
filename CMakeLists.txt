cmake_minimum_required(VERSION 3.10)
project(OOP_Laba_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Используем системный GTest
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

include_directories(include)

add_executable(main 
    src/main.cpp 
    src/hexagon.cpp 
    src/octagon.cpp 
    src/triangle.cpp 
    src/array.cpp 
    src/figure.cpp
)

add_executable(test_figures 
    tests/test_main.cpp
    tests/test_figures.cpp 
    tests/test_array.cpp
    src/hexagon.cpp 
    src/octagon.cpp 
    src/triangle.cpp 
    src/array.cpp 
    src/figure.cpp
)

target_link_libraries(test_figures GTest::gtest GTest::gtest_main Threads::Threads)

enable_testing()
add_test(NAME FigureTests COMMAND test_figures)

add_custom_target(run_tests
    COMMAND ./test_figures
    DEPENDS test_figures
    COMMENT "Running Figure tests"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)