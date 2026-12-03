# memory.c is compiled with NDEBUG, memory-dev.c without it; each file checks itself.
add_library(lang STATIC
  assert.c
  except.c
  memory.c
  memory-dev.c
  atom.c
  arena.c)
target_include_directories(lang PUBLIC include)
target_link_libraries(lang PRIVATE project_warnings project_options)

add_module_tests(lang
  except_h except
  assert_h assert
  macros_h
  memory_h memory-dev
  atom
  arena)
