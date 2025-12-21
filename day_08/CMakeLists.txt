add_executable(connect_circuits)

target_sources(connect_circuits
        PRIVATE
        connect_circuits.cpp
)

target_compile_definitions(connect_circuits
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(connect_circuits
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
