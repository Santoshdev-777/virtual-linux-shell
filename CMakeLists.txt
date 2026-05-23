cmake_minimum_required(VERSION 3.16)

project(
    virtual_linux_shell
    VERSION 1.0.0
    DESCRIPTION "An in-memory Linux-style shell simulator written in C++"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(virtual_shell
    src/FileSystemNode.cpp
    src/Shell.cpp
    src/Utilities.cpp
    src/VirtualFileSystem.cpp
)

target_include_directories(virtual_shell
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(virtual_shell PRIVATE /W4 /permissive-)
else()
    target_compile_options(virtual_shell PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(vshell src/main.cpp)
target_link_libraries(vshell PRIVATE virtual_shell)

enable_testing()

add_executable(vshell_smoke_tests tests/smoke_tests.cpp)
target_link_libraries(vshell_smoke_tests PRIVATE virtual_shell)

add_test(NAME smoke_tests COMMAND vshell_smoke_tests)
