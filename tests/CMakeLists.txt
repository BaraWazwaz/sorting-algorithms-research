add_executable(insertion_sort_test
    algorithms/insertion_sort_test.cpp
)
target_link_libraries(insertion_sort_test PRIVATE sorting_algorithms)
target_compile_options(insertion_sort_test PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME insertion_sort_test COMMAND insertion_sort_test)

add_executable(merge_sort_test
    algorithms/merge_sort_test.cpp
)
target_link_libraries(merge_sort_test PRIVATE sorting_algorithms)
target_compile_options(merge_sort_test PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME merge_sort_test COMMAND merge_sort_test)

