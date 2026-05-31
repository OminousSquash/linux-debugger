cmake_minimum_required(VERSION 3.10)
project(linux-debugger)

# Build libelfin via its own Makefile only when outputs are missing
add_custom_command(
    OUTPUT ${CMAKE_SOURCE_DIR}/ext/libelfin/elf/libelf++.so
           ${CMAKE_SOURCE_DIR}/ext/libelfin/dwarf/libdwarf++.so
    COMMAND make
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/ext/libelfin
    COMMENT "Building libelfin"
)
add_custom_target(libelfin DEPENDS
    ${CMAKE_SOURCE_DIR}/ext/libelfin/elf/libelf++.so
    ${CMAKE_SOURCE_DIR}/ext/libelfin/dwarf/libdwarf++.so
)

# Your executable
add_executable(debugger
    src/main.cpp
    src/debugger.cpp
    src/helpers.cpp
    ext/linenoise/linenoise.c
)

# Depend on libelfin being built first
add_dependencies(debugger libelfin)

# Include headers
target_include_directories(debugger PRIVATE
    ext/linenoise
    ext/libelfin
)

# Link libelfin
target_link_libraries(debugger
    ${CMAKE_SOURCE_DIR}/ext/libelfin/dwarf/libdwarf++.so
    ${CMAKE_SOURCE_DIR}/ext/libelfin/elf/libelf++.so
)