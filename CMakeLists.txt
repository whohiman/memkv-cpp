cmake_minimum_required(VERSION 3.12)
project(memkv_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE MEMKV_LIB_SOURCES "src/*.cpp")
list(FILTER MEMKV_LIB_SOURCES EXCLUDE REGEX "main\\.cpp$")

add_library(memkv STATIC ${MEMKV_LIB_SOURCES})
target_include_directories(memkv PUBLIC include)

add_executable(memkv_cli src/main.cpp)
target_link_libraries(memkv_cli PRIVATE memkv)

enable_testing()
add_executable(memkv_tests tests/test_main.cpp)
target_include_directories(memkv_tests PRIVATE tests)
target_link_libraries(memkv_tests PRIVATE memkv)
add_test(NAME memkv_unit_tests COMMAND memkv_tests)
