cmake_minimum_required(VERSION 3.16)
project(ToyBASIC)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

# Find lex and yacc
find_program(LEX_EXECUTABLE lex)
find_program(YACC_EXECUTABLE yacc)

if(NOT LEX_EXECUTABLE)
    message(FATAL_ERROR "lex not found")
endif()

if(NOT YACC_EXECUTABLE)
    message(FATAL_ERROR "yacc not found")
endif()

# Include directories
include_directories(include)
include_directories(${CMAKE_BINARY_DIR})
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(${SDL2_TTF_INCLUDE_DIRS})

# Generate font header from binary data
add_custom_target(font_data
    COMMAND xxd -i -n font_data ${CMAKE_SOURCE_DIR}/fonts/IBMPlexMono-Regular.ttf > ${CMAKE_BINARY_DIR}/font_data.h
    DEPENDS ${CMAKE_SOURCE_DIR}/fonts/IBMPlexMono-Regular.ttf
    COMMENT "Generating font data header"
)

# Generate lex/yacc files for BASIC parser
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/basic.tab.c ${CMAKE_BINARY_DIR}/basic.tab.h
    COMMAND ${YACC_EXECUTABLE} -d -b basic -p basic -o ${CMAKE_BINARY_DIR}/basic.tab.c ${CMAKE_SOURCE_DIR}/parser/basic.y
    DEPENDS ${CMAKE_SOURCE_DIR}/parser/basic.y
    COMMENT "Generating BASIC parser"
)

add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/basic.yy.c
    COMMAND ${LEX_EXECUTABLE} -P basic -o ${CMAKE_BINARY_DIR}/basic.yy.c ${CMAKE_SOURCE_DIR}/parser/basic.l
    DEPENDS ${CMAKE_SOURCE_DIR}/parser/basic.l ${CMAKE_BINARY_DIR}/basic.tab.h
    COMMENT "Generating BASIC lexer"
)

# Generate lex/yacc files for monitor parser
add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/monitor.tab.c ${CMAKE_BINARY_DIR}/monitor.tab.h
    COMMAND ${YACC_EXECUTABLE} -d -b monitor -p monitor -o ${CMAKE_BINARY_DIR}/monitor.tab.c ${CMAKE_SOURCE_DIR}/parser/monitor.y
    DEPENDS ${CMAKE_SOURCE_DIR}/parser/monitor.y
    COMMENT "Generating monitor parser"
)

add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/monitor.yy.c
    COMMAND ${LEX_EXECUTABLE} -P monitor -o ${CMAKE_BINARY_DIR}/monitor.yy.c ${CMAKE_SOURCE_DIR}/parser/monitor.l
    DEPENDS ${CMAKE_SOURCE_DIR}/parser/monitor.l ${CMAKE_BINARY_DIR}/monitor.tab.h
    COMMENT "Generating monitor lexer"
)

# Add executable
add_executable(toybasic
    src/main.cpp
    src/colors.cpp
    src/init.cpp
    src/events.cpp
    src/text.cpp
    src/graphics.cpp
    src/fm.cpp
    src/sound.cpp
    src/render.cpp
    src/input.cpp
    src/cursor.cpp
    src/interpreter.cpp
    src/program.cpp
    src/io.cpp
    src/branch.cpp
    src/loop.cpp
    src/sub.cpp
    src/decl.cpp
    src/math.cpp
    src/string.cpp
    src/control.cpp
    src/ast.cpp
    src/monitor.cpp
    ${CMAKE_BINARY_DIR}/basic.tab.c
    ${CMAKE_BINARY_DIR}/basic.yy.c
    ${CMAKE_BINARY_DIR}/monitor.tab.c
    ${CMAKE_BINARY_DIR}/monitor.yy.c
)

# Make sure font header is generated before building
add_dependencies(toybasic font_data)

# Link libraries
target_link_libraries(toybasic ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARIES})
target_compile_options(toybasic PRIVATE ${SDL2_CFLAGS_OTHER})
target_link_directories(toybasic PRIVATE /usr/local/lib)
