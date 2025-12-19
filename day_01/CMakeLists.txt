add_executable(find_password)

target_sources(find_password
        PRIVATE
        find_password.cpp
)

target_compile_definitions(find_password
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(find_password
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)