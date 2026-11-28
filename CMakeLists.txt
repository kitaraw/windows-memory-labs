cmake_minimum_required(VERSION 3.20)

project(windows_memory_labs VERSION 1.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "This project requires Windows and the Win32 API.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(memory_lab_options INTERFACE)
target_include_directories(memory_lab_options INTERFACE include)

if(MSVC)
    target_compile_options(memory_lab_options INTERFACE /W4 /permissive-)
else()
    target_compile_options(
        memory_lab_options
        INTERFACE -Wall -Wextra -Wpedantic -Werror
    )
endif()

function(add_memory_lab target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE memory_lab_options kernel32)
endfunction()

add_memory_lab(heap-basics src/heap_basics.cpp)
add_memory_lab(heap-comparison src/heap_comparison.cpp)
add_memory_lab(virtual-memory src/virtual_memory.cpp)
