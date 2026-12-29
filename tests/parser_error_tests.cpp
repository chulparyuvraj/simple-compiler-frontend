#include "../include/lexer.h"
#include "../include/parser.h"

#include <iostream>
#include <stdexcept>
#include <string>

bool parseFailsWith(const std::string& source, const std::string& expected) {
    Lexer lexer(source);
    Parser parser(lexer.tokenize());

    try {
        parser.parse();
    } catch (const std::runtime_error& error) {
        return std::string(error.what()).find(expected) != std::string::npos;
    }
    return false;
}

int main() {
    if (!parseFailsWith("int x = 1; @", "Unexpected token '@'")) {
        std::cerr << "Invalid statement token was not reported\n";
        return 1;
    }

    if (!parseFailsWith("print ;", "in expression")) {
        std::cerr << "Malformed expression was not reported\n";
        return 1;
    }

    if (!parseFailsWith("if (x) { print x;", "expected '}' before end of input")) {
        std::cerr << "Unterminated if block was not reported\n";
        return 1;
    }

    return 0;
}
