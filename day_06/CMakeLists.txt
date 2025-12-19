add_executable(trash_compactor)

target_sources(trash_compactor
        PRIVATE
        trash_compactor.cpp
)

target_compile_definitions(trash_compactor
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(trash_compactor
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
