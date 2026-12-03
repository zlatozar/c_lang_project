add_library(logger STATIC log.c)
target_include_directories(logger PUBLIC include)
target_link_libraries(logger PRIVATE project_warnings project_options)

add_module_tests(logger log)
