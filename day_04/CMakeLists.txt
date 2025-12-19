if (NOT ${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang")
    message(AUTHOR_WARNING "The solution to this quiz needs a compiler supporting c++23 mdspan")
    return()
endif ()

set_directory_properties(
        PROPERTIES
        COMPILE_OPTIONS -stdlib=libc++
        LINK_OPTIONS -stdlib=libc++
)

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
        ${CMAKE_SOURCE_DIR}/include
)
