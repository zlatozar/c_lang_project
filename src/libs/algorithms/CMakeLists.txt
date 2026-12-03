add_library(algorithms STATIC array.c)
target_sources(algorithms PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
  include/algorithms/array.h)
target_link_libraries(algorithms
  PRIVATE lang project_warnings project_options)

add_module_tests(algorithms array)
