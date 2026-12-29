#include <iostream>
#include <exception>
#include <string>
#include <vector>
#include "../include/lexer.h"
#include "../include/parser.h"

void printAST(const ASTNode* node, int indent = 0) {
    if (!node) return;
    for (int i = 0; i < indent; ++i) std::cout << "  ";
    std::cout << (int)node->type << ": " << node->value << std::endl;
    for (const auto& child : node->children) {
        printAST(child.get(), indent + 1);
    }
}

int main() {
    std::string source = "int x = 10; if (x) { print x + 5; }";
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();

    std::cout << "Tokens:" << std::endl;
    for (const auto& token : tokens) {
        std::cout << "  Type: " << (int)token.type << ", Value: " << token.value << std::endl;
    }

    Parser parser(tokens);
    try {
        auto ast = parser.parse();
        std::cout << "\nAST:" << std::endl;
        printAST(ast.get());
    } catch (const std::exception& error) {
        std::cerr << "Parse error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
