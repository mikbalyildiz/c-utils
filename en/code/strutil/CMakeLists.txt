cmake_minimum_required(VERSION 3.10)
project(strutil VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(strutil src/strutil.c)
target_include_directories(strutil PUBLIC include)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(strutil PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(STRUTIL_BUILD_TESTS "Build the strutil test suite" ON)
if(STRUTIL_BUILD_TESTS)
    enable_testing()
    add_executable(test_strutil tests/test_strutil.c)
    target_link_libraries(test_strutil PRIVATE strutil)
    add_test(NAME strutil COMMAND test_strutil)
endif()
