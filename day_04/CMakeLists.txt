cmake_minimum_required(VERSION 3.28)

project(AoC2025
        VERSION 1.0.0
        HOMEPAGE_URL "https://www.github.com/gbellizio/aoc2025.git"
        DESCRIPTION "Advent of Code 2025"
        LANGUAGES CXX
)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_executable(count_rolls)

target_sources(count_rolls
        PRIVATE
        count_rolls.cpp
)

target_compile_definitions(count_rolls
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(count_rolls
        PRIVATE
        ${CMAKE_SOURCE_DIR}/../include
)
