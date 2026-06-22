cmake_minimum_required(VERSION 3.15)
project(embedded_perf)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)

#! By default -- build release version if not specified otherwise.
if (NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif ()

add_library(micro_prof INTERFACE)

target_include_directories(micro_prof INTERFACE include/micro_prof)

set(USE_ASAN OFF CACHE BOOL "Use Address Sanitizer")

add_executable(embedded_perf src/main.cpp)


if(USE_ASAN)
    target_compile_options(embedded_perf PUBLIC "-fsanitize=address")
    target_link_options(embedded_perf PUBLIC "-fsanitize=address")
endif()

target_link_libraries(embedded_perf PRIVATE micro_prof)

target_compile_options(embedded_perf PRIVATE -Wall -Wextra -Wpedantic -Werror)