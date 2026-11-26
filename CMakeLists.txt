cmake_minimum_required(VERSION 3.20)
project(sorting_research LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enforce -O2 for GNU GCC Release builds (CMake defaults to -O3).
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG" CACHE STRING
        "Flags used by the CXX compiler during RELEASE builds." FORCE)
endif()

add_library(sorting_algorithms STATIC
    src/algorithms/insertion_sort.cpp
    src/algorithms/merge_sort.cpp
)
target_include_directories(sorting_algorithms PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(sorting_algorithms PRIVATE -Wall -Wextra -Wpedantic)

add_library(dataset_generator STATIC
    src/data/dataset_generator.cpp
)
target_include_directories(dataset_generator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(dataset_generator PRIVATE -Wall -Wextra -Wpedantic)

add_library(benchmark_lib STATIC
    src/benchmark/timer.cpp
    src/benchmark/result_writer.cpp
    src/benchmark/benchmark_runner.cpp
)
target_include_directories(benchmark_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(benchmark_lib PUBLIC
    sorting_algorithms
    dataset_generator
)
target_compile_options(benchmark_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(sorting_benchmark
    src/main.cpp
)
target_link_libraries(sorting_benchmark PRIVATE
    benchmark_lib
)
target_compile_options(sorting_benchmark PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_subdirectory(tests)
