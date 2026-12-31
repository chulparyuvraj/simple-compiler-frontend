#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include <string>
#include "lexer.h"

enum class ASTNodeType {
    PROGRAM,
    VAR_DECL,
    ASSIGNMENT,
    IF_STMT,
    PRINT_STMT,
    EXPR,
    BINARY_EXPR,
    LITERAL,
    VARIABLE,
    UNARY_EXPR
};

struct ASTNode {
    ASTNodeType type;
    std::string value;
    std::vector<std::unique_ptr<ASTNode>> children;

    ASTNode(ASTNodeType type, const std::string& value = "") : type(type), value(value) {}
};

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    std::unique_ptr<ASTNode> parse();

private:
    std::vector<Token> tokens;
    size_t pos;

    Token peek();
    Token advance();
    bool match(TokenType type);

    std::unique_ptr<ASTNode> program();
    std::unique_ptr<ASTNode> statement();
    std::unique_ptr<ASTNode> varDecl();
    std::unique_ptr<ASTNode> assignment();
    std::unique_ptr<ASTNode> ifStmt();
    std::unique_ptr<ASTNode> printStmt();
    std::unique_ptr<ASTNode> expression();
    std::unique_ptr<ASTNode> equality();
    std::unique_ptr<ASTNode> comparison();
    std::unique_ptr<ASTNode> addition();
    std::unique_ptr<ASTNode> multiplication();
    std::unique_ptr<ASTNode> unary();
    std::unique_ptr<ASTNode> primary();
};

#endif // PARSER_H
