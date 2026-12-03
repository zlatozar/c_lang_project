# memory.c is compiled with NDEBUG, memory-dev.c without it; each file checks itself.
add_library(lang STATIC
  assert.c
  except.c
  memory.c
  memory-dev.c
  atom.c
  arena.c)
target_sources(lang PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
  include/lang/arena.h
  include/lang/assert.h
  include/lang/atom.h
  include/lang/except.h
  include/lang/extend.h
  include/lang/macros.h
  include/lang/memory.h)
target_link_libraries(lang PRIVATE project_warnings project_options)

add_module_tests(lang
  except_h except
  assert_h assert
  macros_h
  memory_h memory-dev
  atom
  arena)
