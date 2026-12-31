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

bool parsesNegativeOperands() {
    Lexer lexer("print -3 * 2; print 1 * -2;");
    Parser parser(lexer.tokenize());
    auto program = parser.parse();

    if (program->children.size() != 2) return false;
    for (std::size_t i = 0; i < program->children.size(); ++i) {
        const auto& statement = program->children[i];
        if (statement->type != ASTNodeType::PRINT_STMT || statement->children.size() != 1) return false;
        const ASTNode* product = statement->children[0].get();
        if (product->type != ASTNodeType::BINARY_EXPR || product->value != "*" || product->children.size() != 2) return false;

        const std::size_t negativeIndex = i == 0 ? 0 : 1;
        const ASTNode* negative = product->children[negativeIndex].get();
        const ASTNode* other = product->children[1 - negativeIndex].get();
        if (negative->type != ASTNodeType::UNARY_EXPR || negative->value != "-" || negative->children.size() != 1) return false;
        if (negative->children[0]->type != ASTNodeType::LITERAL ||
            negative->children[0]->value != (i == 0 ? "3" : "2")) return false;
        if (other->type != ASTNodeType::LITERAL || other->value != (i == 0 ? "2" : "1")) return false;
    }
    return true;
}

bool isBinary(const ASTNode* node, const std::string& op) {
    return node && node->type == ASTNodeType::BINARY_EXPR && node->value == op && node->children.size() == 2;
}

bool parsesComparisonOperators() {
    const std::vector<std::string> operators = {"<", "<=", ">", ">=", "==", "!="};
    std::string source;
    for (const auto& op : operators) {
        source += "print left " + op + " right; ";
    }

    Lexer lexer(source);
    Parser parser(lexer.tokenize());
    auto program = parser.parse();
    if (program->children.size() != operators.size()) return false;
    for (std::size_t i = 0; i < operators.size(); ++i) {
        const ASTNode* statement = program->children[i].get();
        if (statement->type != ASTNodeType::PRINT_STMT || statement->children.size() != 1 ||
            !isBinary(statement->children[0].get(), operators[i])) return false;
    }

    Lexer precedenceLexer("print 1 + 2 * 3 < 8; print a < b == c >= d;");
    Parser precedenceParser(precedenceLexer.tokenize());
    auto precedenceProgram = precedenceParser.parse();
    if (precedenceProgram->children.size() != 2) return false;

    const ASTNode* ordered = precedenceProgram->children[0]->children[0].get();
    if (!isBinary(ordered, "<") || !isBinary(ordered->children[0].get(), "+") ||
        !isBinary(ordered->children[0]->children[1].get(), "*")) return false;

    const ASTNode* equality = precedenceProgram->children[1]->children[0].get();
    if (!isBinary(equality, "==") || !isBinary(equality->children[0].get(), "<") ||
        !isBinary(equality->children[1].get(), ">=")) return false;

    Lexer ifLexer("if (x >= 10) { print x; }");
    Parser ifParser(ifLexer.tokenize());
    auto ifProgram = ifParser.parse();
    return ifProgram->children.size() == 1 &&
           ifProgram->children[0]->type == ASTNodeType::IF_STMT &&
           isBinary(ifProgram->children[0]->children[0].get(), ">=");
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

    if (!parsesNegativeOperands()) {
        std::cerr << "Unary negation was not parsed with multiplication precedence\n";
        return 1;
    }

    if (!parsesComparisonOperators()) {
        std::cerr << "Comparison operators or their precedence were parsed incorrectly\n";
        return 1;
    }

    return 0;
}
