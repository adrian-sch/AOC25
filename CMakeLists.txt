cmake_minimum_required(VERSION 3.20)
project(AdventOfCode CXX)

set(CMAKE_CXX_STANDARD 20)

# Collect all day directories automatically
file(GLOB DAY_DIRS RELATIVE ${CMAKE_SOURCE_DIR} "day*")

# Add utils first
add_subdirectory(utils)

# Aggregate custom targets
add_custom_target(run_all)
add_custom_target(run_tests)

foreach(day ${DAY_DIRS})
    if (IS_DIRECTORY "${CMAKE_SOURCE_DIR}/${day}")
        add_subdirectory(${day})
    endif()
endforeach()