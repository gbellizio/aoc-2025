add_executable(find_invalid_ids)

target_sources(find_invalid_ids
        PRIVATE
        find_invalid_ids.cpp
)

target_compile_definitions(find_invalid_ids
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

add_executable(find_invalid_ids_coroutines)

target_sources(find_invalid_ids_coroutines
        PRIVATE
        find_invalid_ids_coroutines.cpp
)

target_compile_definitions(find_invalid_ids_coroutines
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)
