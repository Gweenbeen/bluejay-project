# CMakeLists.txt - Tests

add_executable(bjctest
	test.c
)

target_link_libraries(bjctest PRIVATE bjclib)