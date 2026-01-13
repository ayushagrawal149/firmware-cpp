cmake_minimum_required(VERSION 3.16)
project(LinkedListOperations LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(linkedLists
  src/linkedLists.cpp
)

target_include_directories(linkedLists PRIVATE include)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(linkedLists PRIVATE -Wall -Wextra -O2)
endif()