# Standalone host project. No iOS SDK or Wine build required.
cmake_minimum_required(VERSION 3.20)
project(madeira_perf LANGUAGES C CXX)

find_package(Threads REQUIRED)
get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(winios "${root}/app/Madeira/Winios")
if(NOT EXISTS "${root}/dxmt/src/dxmt/dxmt_command_list.hpp")
  message(FATAL_ERROR "Run git submodule update --init dxmt at the repository root")
endif()

add_library(host_input STATIC "${winios}/WiniosGamepad.c" "${winios}/WiniosCursor.c")
target_compile_features(host_input PRIVATE c_std_11 PUBLIC cxx_std_20)
target_include_directories(host_input PUBLIC "${winios}")
target_include_directories(host_input SYSTEM PUBLIC "${root}/dxmt/src")
target_link_libraries(host_input PUBLIC Threads::Threads)

add_executable(check_workloads check.cpp)
target_compile_options(check_workloads PRIVATE -UNDEBUG)
target_link_libraries(check_workloads PRIVATE host_input)

include(FetchContent)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
FetchContent_Declare(google_benchmark
  GIT_REPOSITORY https://github.com/CodSpeedHQ/codspeed-cpp.git
  GIT_TAG 0c9cd95d8a5674e283a7e8df90bdd1523f4ae5c0 # v3.0.1
  SOURCE_SUBDIR google_benchmark)
FetchContent_MakeAvailable(google_benchmark)
add_executable(madeira_bench bench.cpp)
target_link_libraries(madeira_bench PRIVATE host_input benchmark::benchmark)
