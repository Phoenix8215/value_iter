cmake_minimum_required(VERSION 3.10)

project(ValueIterationRL VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

include_directories(include)

set(SOURCES
    src/gridworld.cpp
    src/value_iteration.cpp
    src/main.cpp
)

add_executable(value_iteration ${SOURCES})

set(LIB_SOURCES
    src/gridworld.cpp
    src/value_iteration.cpp
)

add_library(rl_core ${LIB_SOURCES})
target_include_directories(rl_core PUBLIC include)

target_link_libraries(value_iteration rl_core)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
