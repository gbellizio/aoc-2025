add_executable(find_maximum_joltage)

target_sources(find_maximum_joltage
        PRIVATE
        find_maximum_joltage.cpp
)

target_compile_definitions(find_maximum_joltage
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(find_maximum_joltage
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
