cmake_minimum_required(VERSION 3.20)

project(blockyblocks LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(SDL3 CONFIG REQUIRED)

add_executable(blockyblocks
    src/bb_stb.c
    src/bb_math.c
    src/bb_input.c
    src/bb_world.c
    src/bb_shader.c
    src/bb_main.c)

target_include_directories(blockyblocks
    PUBLIC
    vendor
    vendor/glad/include)

target_link_libraries(blockyblocks
    PRIVATE
    SDL3::SDL3)

if(UNIX)
    target_link_libraries(blockyblocks PRIVATE m)
endif()

if(WIN32 AND TARGET SDL3::SDL3-shared)
    add_custom_command(TARGET blockyblocks POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3-shared>
            $<TARGET_FILE_DIR:blockyblocks>
        VERBATIM)
endif()

if(MSVC)
    target_compile_definitions(blockyblocks PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(blockyblocks PRIVATE /W4)
endif()

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU" AND NOT CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(blockyblocks PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Wvla
        $<$<CONFIG:Debug>:-g>
        $<$<CONFIG:Debug>:-Og>)
endif()
