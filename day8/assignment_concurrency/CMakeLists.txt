cmake_minimum_required(VERSION 3.10)
project(ConcurrencyDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(concurrency_demo
    src/main.cpp
    src/race_condition.cpp
    src/mutex_demo.cpp
    src/lock_guard_demo.cpp
    src/unique_lock_demo.cpp
    src/timed_mutex_demo.cpp
)

target_include_directories(concurrency_demo PRIVATE include)
target_link_libraries(concurrency_demo PRIVATE Threads::Threads)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(concurrency_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
