add_executable(c-lang-project main.c)
# Static libraries link in dependency order: users before the libraries they use.
target_link_libraries(c-lang-project PRIVATE
  data_structs algorithms lang logger
  project_warnings project_options)

add_subdirectory(paradigms)
