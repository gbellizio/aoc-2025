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

add_subdirectory(day_01) #2
add_subdirectory(day_02) #2
add_subdirectory(day_03) #2
#add_subdirectory(day_04) #2
add_subdirectory(day_05) #2
add_subdirectory(day_06) #2
add_subdirectory(day_07) #2
#add_subdirectory(day_08) #2
#add_subdirectory(day_09) #1
#add_subdirectory(day_11) #2
