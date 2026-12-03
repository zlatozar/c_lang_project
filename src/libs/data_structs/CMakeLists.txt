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
target_sources(data_structs PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
  include/data_structs/binary_tree.h
  include/data_structs/circ_list.h
  include/data_structs/double_list.h
  include/data_structs/graph_adj_list.h
  include/data_structs/graph_rep.h
  include/data_structs/heap.h
  include/data_structs/list.h
  include/data_structs/list_rep.h
  include/data_structs/list_stack.h
  include/data_structs/queue.h
  include/data_structs/sparse_matrix.h
  include/data_structs/stack.h)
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
