# CMakeLists.txt - Tests

add_executable(bjctest
	test.c
	support/test_array.c
	support/test_tmemory.c
	driver/test_identifier_table.c
	lexer/test_lexer.c
)

target_link_libraries(bjctest PRIVATE bjclib)

target_include_directories(bjclib
	PUBLIC ${CMAKE_SOURCE_DIR}/test
)