cmake_minimum_required(VERSION 3.14)

project(Homework1 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
enable_testing() 


# All .cpp files in the library
set(LIB_SOURCES
    src/registration_plate.cpp
    src/ucn.cpp
    src/vehicle_register.cpp
)

# Static library
add_library(vehicle_lib STATIC ${LIB_SOURCES})

target_include_directories(vehicle_lib PUBLIC include)


# Tests with Catch2
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.4.0
)
FetchContent_MakeAvailable(Catch2)

set(TEST_SOURCES
    tests/registration_plate_tests.cpp
    tests/ucn_tests.cpp
    tests/vehicle_register_tests.cpp
)

add_executable(tests ${TEST_SOURCES})
target_link_libraries(tests PRIVATE vehicle_lib Catch2::Catch2WithMain)
target_include_directories(tests PRIVATE include)

include(Catch)
catch_discover_tests(tests)

# main.cpp
add_executable(main main.cpp)
target_link_libraries(main PRIVATE vehicle_lib)
target_include_directories(main PRIVATE include)
