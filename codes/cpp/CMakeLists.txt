cmake_minimum_required(VERSION 3.20)
project(hello_algo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

enable_testing()

function(add_examples chapter)
    foreach(name IN LISTS ARGN)
        add_executable(${name} ${chapter}/${name}.cpp)
        add_test(NAME ${name} COMMAND ${name})
    endforeach()
endfunction()

add_examples(chapter_computational_complexity
    iteration
    recursion
    space_complexity
    time_complexity
    worst_best_time_complexity
    complexity_exercises
)

add_examples(chapter_array_and_linkedlist
    array
    linked_list
    list
    my_list
)

add_examples(chapter_stack_and_queue
    array_deque
    array_queue
    array_stack
    deque
    linkedlist_deque
    linkedlist_queue
    linkedlist_stack
    queue
    stack
)

add_examples(chapter_hashing
    hash_map
    array_hash_map_test
    hash_map_chaining
    hash_map_open_addressing
    simple_hash
    built_in_hash
)

add_examples(chapter_tree
    avl_tree
    binary_search_tree
    binary_tree
    binary_tree_bfs
    binary_tree_dfs
    array_binary_tree
)

add_examples(chapter_heap
    heap
    my_heap
    top_k
)

add_examples(chapter_graph
    graph_bfs
    graph_dfs
    graph_adjacency_list_test
    graph_adjacency_matrix
)

add_examples(chapter_searching
    binary_search
    binary_search_insertion
    binary_search_edge
    linear_search
    hashing_search
    two_sum
)

add_examples(chapter_sorting
    selection_sort
    bubble_sort
    insertion_sort
    merge_sort
    quick_sort
    heap_sort
    bucket_sort
    counting_sort
    radix_sort
)

add_examples(chapter_divide_and_conquer
    binary_search_recur
    build_tree
    hanota
    fast_power
)

add_examples(chapter_backtracking
    preorder_traversal_i_compact
    preorder_traversal_ii_compact
    preorder_traversal_iii_compact
    preorder_traversal_iii_template
    permutations_i
    permutations_ii
    n_queens
    subset_sum_i_naive
    subset_sum_i
    subset_sum_ii
)

add_examples(chapter_dynamic_programming
    climbing_stairs_backtrack
    climbing_stairs_dfs
    climbing_stairs_dfs_mem
    climbing_stairs_dp
    climbing_stairs_constraint_dp
    min_cost_climbing_stairs_dp
    min_path_sum
    knapsack
    unbounded_knapsack
    coin_change
    coin_change_ii
    edit_distance
)

add_examples(chapter_greedy
    coin_change_greedy
    fractional_knapsack
    max_capacity
    max_product_cutting
)
