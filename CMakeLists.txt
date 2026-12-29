cmake_minimum_required(VERSION 3.10)
project(SimpleCompiler)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(compiler 
    src/main.cpp 
    src/lexer/lexer.cpp 
    src/parser/parser.cpp
)

include(CTest)
if(BUILD_TESTING)
    add_executable(parser_error_tests
        tests/parser_error_tests.cpp
        src/lexer/lexer.cpp
        src/parser/parser.cpp
    )
    add_test(NAME parser_error_tests COMMAND parser_error_tests)
endif()
