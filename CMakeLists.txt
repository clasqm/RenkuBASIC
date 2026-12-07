cmake_minimum_required(VERSION 3.20)

project(RenkuBASIC VERSION 1.8.3.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# The yab sources predate C++11 and assign string literals to char*.
# Keep the compiler permissive instead of rewriting the whole codebase.
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-fpermissive>)

add_subdirectory(src)
