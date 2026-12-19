# CMakeLists.txt

cmake_minimum_required(VERSION 3.15)

project(
	bjc
	VERSION 1.0.0
	LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

add_library(bjclib
	STATIC
		lib/support/tmemory.c
		lib/support/bump_arena.c
		lib/driver/compiler.c
		lib/driver/options.c
		lib/driver/identifier_table.c
		lib/driver/token_kinds.c
		lib/source/source.c
		lib/lexer/lexer.c
		lib/ast/ast.c
		lib/parser/parser.c
)

target_include_directories(bjclib
	PUBLIC ${CMAKE_SOURCE_DIR}/lib
)

add_executable(${PROJECT_NAME}
	lib/main.c
)

target_link_libraries(${PROJECT_NAME}
	PRIVATE bjclib
)

add_subdirectory(test)