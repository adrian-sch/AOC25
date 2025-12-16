# Extract folder name (day01, day02, ...)
get_filename_component(DAY_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

# Executable name: aoc_day01 (safe!)
set(TARGET_NAME "aoc_${DAY_NAME}")

add_executable(${TARGET_NAME} main.cpp)

# Link utils
target_link_libraries(${TARGET_NAME} utils)

# ---------- Run with puzzle input ----------
add_custom_target(run_${DAY_NAME}
    COMMAND ${TARGET_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/puzzle.txt
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# ---------- Run with test input ----------
add_custom_target(test_${DAY_NAME}
    COMMAND ${TARGET_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/test.txt
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)

# Add to global targets
add_dependencies(run_all run_${DAY_NAME})
add_dependencies(run_tests test_${DAY_NAME})