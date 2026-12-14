# CMakeLists.txt - Tests

add_executable(bjctest
	test.c
	test_array.c
	test_tmemory.c
)

target_link_libraries(bjctest PRIVATE bjclib)