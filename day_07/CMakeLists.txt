add_executable(count_splits)

target_sources(count_splits
        PRIVATE
        count_splits.cpp
)

target_compile_definitions(count_splits
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(count_splits
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
