#include "../../include/parser.h"
#include <iostream>
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

Token Parser::peek() {
    if (pos >= tokens.size()) return {TokenType::END_OF_FILE, "", 0, 0};
    return tokens[pos];
}

Token Parser::advance() {
    return tokens[pos++];
}

bool Parser::match(TokenType type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

std::unique_ptr<ASTNode> Parser::program() {
    auto node = std::make_unique<ASTNode>(ASTNodeType::PROGRAM);
    while (peek().type != TokenType::END_OF_FILE) {
        node->children.push_back(statement());
    }
    return node;
}

std::unique_ptr<ASTNode> Parser::statement() {
    if (peek().type == TokenType::INT) return varDecl();
    if (peek().type == TokenType::IF) return ifStmt();
    if (peek().type == TokenType::PRINT) return printStmt();
    if (peek().type == TokenType::IDENTIFIER) return assignment();
    const Token token = peek();
    throw std::runtime_error("Unexpected token '" + token.value + "' at line " +
                             std::to_string(token.line) + ", column " +
                             std::to_string(token.column));
}

std::unique_ptr<ASTNode> Parser::varDecl() {
    advance(); // 'int'
    Token name = advance(); // identifier
    auto node = std::make_unique<ASTNode>(ASTNodeType::VAR_DECL, name.value);
    if (match(TokenType::ASSIGN)) {
        node->children.push_back(expression());
    }
    match(TokenType::SEMICOLON);
    return node;
}

std::unique_ptr<ASTNode> Parser::assignment() {
    Token name = advance(); // identifier
    match(TokenType::ASSIGN);
    auto node = std::make_unique<ASTNode>(ASTNodeType::ASSIGNMENT, name.value);
    node->children.push_back(expression());
    match(TokenType::SEMICOLON);
    return node;
}

std::unique_ptr<ASTNode> Parser::ifStmt() {
    advance(); // 'if'
    match(TokenType::LPAREN);
    auto node = std::make_unique<ASTNode>(ASTNodeType::IF_STMT);
    node->children.push_back(expression()); // condition
    match(TokenType::RPAREN);
    match(TokenType::LBRACE);
    while (peek().type != TokenType::RBRACE) {
        if (peek().type == TokenType::END_OF_FILE) {
            throw std::runtime_error("Unterminated if statement: expected '}' before end of input");
        }
        node->children.push_back(statement());
    }
    match(TokenType::RBRACE);
    return node;
}

std::unique_ptr<ASTNode> Parser::printStmt() {
    advance(); // 'print'
    auto node = std::make_unique<ASTNode>(ASTNodeType::PRINT_STMT);
    node->children.push_back(expression());
    match(TokenType::SEMICOLON);
    return node;
}

std::unique_ptr<ASTNode> Parser::expression() {
    return equality();
}

std::unique_ptr<ASTNode> Parser::equality() {
    auto node = comparison();
    while (peek().type == TokenType::EQUAL_EQUAL || peek().type == TokenType::NOT_EQUAL) {
        Token op = advance();
        auto newNode = std::make_unique<ASTNode>(ASTNodeType::BINARY_EXPR, op.value);
        newNode->children.push_back(std::move(node));
        newNode->children.push_back(comparison());
        node = std::move(newNode);
    }
    return node;
}

std::unique_ptr<ASTNode> Parser::comparison() {
    auto node = addition();
    while (peek().type == TokenType::LESS || peek().type == TokenType::LESS_EQUAL ||
           peek().type == TokenType::GREATER || peek().type == TokenType::GREATER_EQUAL) {
        Token op = advance();
        auto newNode = std::make_unique<ASTNode>(ASTNodeType::BINARY_EXPR, op.value);
        newNode->children.push_back(std::move(node));
        newNode->children.push_back(addition());
        node = std::move(newNode);
    }
    return node;
}

std::unique_ptr<ASTNode> Parser::addition() {
    auto node = multiplication();
    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        Token op = advance();
        auto newNode = std::make_unique<ASTNode>(ASTNodeType::BINARY_EXPR, op.value);
        newNode->children.push_back(std::move(node));
        newNode->children.push_back(multiplication());
        node = std::move(newNode);
    }
    return node;
}

std::unique_ptr<ASTNode> Parser::multiplication() {
    auto node = unary();
    while (peek().type == TokenType::MULTIPLY || peek().type == TokenType::DIVIDE) {
        Token op = advance();
        auto newNode = std::make_unique<ASTNode>(ASTNodeType::BINARY_EXPR, op.value);
        newNode->children.push_back(std::move(node));
        newNode->children.push_back(unary());
        node = std::move(newNode);
    }
    return node;
}

std::unique_ptr<ASTNode> Parser::unary() {
    if (match(TokenType::MINUS)) {
        auto node = std::make_unique<ASTNode>(ASTNodeType::UNARY_EXPR, "-");
        node->children.push_back(unary());
        return node;
    }
    return primary();
}

std::unique_ptr<ASTNode> Parser::primary() {
    Token t = advance();
    if (t.type == TokenType::NUMBER) return std::make_unique<ASTNode>(ASTNodeType::LITERAL, t.value);
    if (t.type == TokenType::IDENTIFIER) return std::make_unique<ASTNode>(ASTNodeType::VARIABLE, t.value);
    if (t.type == TokenType::LPAREN) {
        auto node = expression();
        match(TokenType::RPAREN);
        return node;
    }
    throw std::runtime_error("Unexpected token '" + t.value + "' at line " +
                             std::to_string(t.line) + ", column " +
                             std::to_string(t.column) + " in expression");
}

std::unique_ptr<ASTNode> Parser::parse() {
    return program();
}
