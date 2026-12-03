add_library(algorithms STATIC array.c)
target_include_directories(algorithms PUBLIC include)
target_link_libraries(algorithms
  PRIVATE lang project_warnings project_options)

add_module_tests(algorithms array)
