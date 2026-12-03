add_library(logger STATIC log.c)
target_sources(logger PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
  include/logger/log.h)
target_link_libraries(logger PRIVATE project_warnings project_options)

add_module_tests(logger log)
