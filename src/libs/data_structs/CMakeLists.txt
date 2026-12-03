add_library(data_structs STATIC
  list_rep.c
  list.c
  circ_list.c
  double_list.c
  list_stack.c
  array_stack.c
  queue.c
  sparse_matrix.c
  binary_tree.c
  heap.c
  graph_adj_list.c)
target_include_directories(data_structs PUBLIC include)
target_link_libraries(data_structs
  PUBLIC lang
  PRIVATE logger project_warnings project_options)

add_module_tests(data_structs
  list circ_list double_list
  list_stack array_stack queue
  sparse_matrix
  binary_tree heap
  graph_adj_list
  LINK logger)
