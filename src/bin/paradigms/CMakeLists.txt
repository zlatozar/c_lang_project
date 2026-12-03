add_executable(polymorphic
  polymorphic/first_impl.c
  polymorphic/second_impl.c
  polymorphic/main.c)
target_include_directories(polymorphic PRIVATE polymorphic/include)
target_link_libraries(polymorphic PRIVATE lang logger project_warnings project_options)

add_executable(flex_array flex_array/example.c)
target_link_libraries(flex_array PRIVATE project_warnings project_options)

add_executable(oop oop/oop.c)
target_link_libraries(oop PRIVATE project_warnings project_options)

# Marc Feeley's Tiny-C compiler is third-party code: build it as written, without our warnings.
add_executable(tinyc tiny_c/tinyc.c)
target_link_libraries(tinyc PRIVATE project_options)
