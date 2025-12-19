add_executable(count_fresh_ingredients)

target_sources(count_fresh_ingredients
        PRIVATE
        count_fresh_ingredients.cpp
)

target_compile_definitions(count_fresh_ingredients
        PRIVATE
        INPUT_FILE_PATH="${CMAKE_CURRENT_LIST_DIR}/input.txt"
)

target_include_directories(count_fresh_ingredients
        PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
