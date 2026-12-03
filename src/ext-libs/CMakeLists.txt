if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/greatest/include/greatest.h)
  message(FATAL_ERROR "greatest is missing. Run: git submodule update --init")
endif()

# Header-only unit test framework. SYSTEM keeps our warnings out of its code.
add_library(greatest INTERFACE)
target_include_directories(greatest SYSTEM INTERFACE greatest/include)
