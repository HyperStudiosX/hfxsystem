
cmake_minimum_required(VERSION 3.16)

project(HFXSystem
    VERSION 1.0.0
    DESCRIPTION "Neon Linux System Information Tool"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hfxsystem
    src/main.cpp
)

target_compile_options(hfxsystem PRIVATE
    -O2
    -Wall
    -Wextra
    -Wpedantic
)

install(
    TARGETS hfxsystem
    RUNTIME DESTINATION bin
)

install(
    FILES packaging/hfxsystem.1
    DESTINATION share/man/man1
)

message(STATUS "HFXSystem version: ${PROJECT_VERSION}")
message(STATUS "C++ standard: C++17")
