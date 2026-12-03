cmake_minimum_required(VERSION 3.24)

project(c_lang_project
  VERSION 0.3.0
  DESCRIPTION "C project template: libraries, unit tests and conventions"
  LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

enable_testing()

# ______________________________________________________________________________
#                                                     Settings for every target

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
  -Wall -Wextra -pedantic -Werror
  -Wnull-dereference -Wformat=2 -Wundef -Wshadow -Wwrite-strings
  -Wstrict-prototypes -Wredundant-decls -Wnested-externs -Wmissing-include-dirs
  -Wconversion -Wparentheses -Wswitch-enum -Wswitch-default
  $<$<C_COMPILER_ID:GNU>:-Wduplicated-cond -Wduplicated-branches -Wlogical-op
                         -Wjump-misses-init -Wcast-align>
  $<$<C_COMPILER_ID:Clang,AppleClang>:-Wreserved-identifier>)

# Compile every public header by itself, in every build, as a client would include it.
set(CMAKE_VERIFY_INTERFACE_HEADER_SETS ON)
add_custom_target(check_headers ALL)
add_dependencies(check_headers all_verify_interface_header_sets)

add_library(project_options INTERFACE)
target_compile_definitions(project_options INTERFACE $<$<CONFIG:Debug>:DEBUG>)
target_compile_options(project_options INTERFACE
  $<$<CONFIG:Debug>:-Og -fno-omit-frame-pointer>)

if(ENABLE_SANITIZERS)
  target_compile_options(project_options INTERFACE -fsanitize=address,undefined)
  target_link_options(project_options INTERFACE -fsanitize=address,undefined)
else()
  # The sanitizers check buffers at run time; without them let the C library do it.
  target_compile_options(project_options INTERFACE
    $<$<CONFIG:Debug>:-U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=2>)
endif()

# Every module has its own test program: queue.c is tested by test/queue.c.
# LINK lists the libraries that the tests use themselves.
function(add_module_tests library)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "LINK")
  foreach(module IN LISTS arg_UNPARSED_ARGUMENTS)
    set(test_name ${library}.${module})
    add_executable(${test_name} test/${module}.c)
    target_link_libraries(${test_name}
      PRIVATE ${library} ${arg_LINK} greatest project_warnings project_options)
    add_test(NAME ${test_name} COMMAND ${test_name})
    set_tests_properties(${test_name} PROPERTIES LABELS ${library})
  endforeach()
endfunction()

# ______________________________________________________________________________
#                                                                       Modules

add_subdirectory(src/ext-libs)
add_subdirectory(src/libs/lang)
add_subdirectory(src/libs/logger)
add_subdirectory(src/libs/data_structs)
add_subdirectory(src/libs/algorithms)
add_subdirectory(src/bin)
add_subdirectory(test)

# ______________________________________________________________________________
#                                                                 Documentation

find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
  set(AWESOME_CSS_DIR ${PROJECT_SOURCE_DIR}/src/ext-libs/doxygen-awesome-css)
  if(NOT EXISTS ${AWESOME_CSS_DIR}/doxygen-awesome.css)
    message(FATAL_ERROR "doxygen-awesome-css is missing. Run: git submodule update --init")
  endif()
  configure_file(tools-setup/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
  add_custom_target(docs
    COMMAND Doxygen::doxygen ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
    COMMENT "Generating API documentation in Docs/api/html"
    VERBATIM)
endif()
