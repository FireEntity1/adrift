cmake_minimum_required(VERSION 3.24)

project(adrift LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Download and build raylib
include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

# Collect source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

# Create executable
add_executable(adrift ${SOURCES})

# Link raylib
target_link_libraries(adrift PRIVATE raylib)

target_include_directories(adrift PRIVATE src)

# Compiler warnings
target_compile_options(adrift PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)