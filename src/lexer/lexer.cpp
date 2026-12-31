#include "../../include/lexer.h"
#include <cctype>
#include <iostream>

Lexer::Lexer(const std::string& source) : source(source), pos(0), line(1), column(1) {}

char Lexer::peek() {
    if (pos >= source.length()) return '\0';
    return source[pos];
}

char Lexer::advance() {
    char c = source[pos++];
    if (c == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (std::isspace(peek())) {
        advance();
    }
}

Token Lexer::identifier() {
    std::string value;
    int startColumn = column;
    while (std::isalnum(peek()) || peek() == '_') {
        value += advance();
    }

    TokenType type = TokenType::IDENTIFIER;
    if (value == "if") type = TokenType::IF;
    else if (value == "print") type = TokenType::PRINT;
    else if (value == "int") type = TokenType::INT;

    return {type, value, line, startColumn};
}

Token Lexer::number() {
    std::string value;
    int startColumn = column;
    while (std::isdigit(peek())) {
        value += advance();
    }
    return {TokenType::NUMBER, value, line, startColumn};
}

Token Lexer::nextToken() {
    skipWhitespace();

    if (pos >= source.length()) {
        return {TokenType::END_OF_FILE, "", line, column};
    }

    char c = peek();
    int startColumn = column;

    if (std::isalpha(c) || c == '_') return identifier();
    if (std::isdigit(c)) return number();

    advance();
    switch (c) {
        case '+': return {TokenType::PLUS, "+", line, startColumn};
        case '-': return {TokenType::MINUS, "-", line, startColumn};
        case '*': return {TokenType::MULTIPLY, "*", line, startColumn};
        case '/': return {TokenType::DIVIDE, "/", line, startColumn};
        case '=':
            if (peek() == '=') {
                advance();
                return {TokenType::EQUAL_EQUAL, "==", line, startColumn};
            }
            return {TokenType::ASSIGN, "=", line, startColumn};
        case '!':
            if (peek() == '=') {
                advance();
                return {TokenType::NOT_EQUAL, "!=", line, startColumn};
            }
            return {TokenType::UNKNOWN, "!", line, startColumn};
        case '<':
            if (peek() == '=') {
                advance();
                return {TokenType::LESS_EQUAL, "<=", line, startColumn};
            }
            return {TokenType::LESS, "<", line, startColumn};
        case '>':
            if (peek() == '=') {
                advance();
                return {TokenType::GREATER_EQUAL, ">=", line, startColumn};
            }
            return {TokenType::GREATER, ">", line, startColumn};
        case ';': return {TokenType::SEMICOLON, ";", line, startColumn};
        case '(': return {TokenType::LPAREN, "(", line, startColumn};
        case ')': return {TokenType::RPAREN, ")", line, startColumn};
        case '{': return {TokenType::LBRACE, "{", line, startColumn};
        case '}': return {TokenType::RBRACE, "}", line, startColumn};
        default: return {TokenType::UNKNOWN, std::string(1, c), line, startColumn};
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    Token token;
    do {
        token = nextToken();
        tokens.push_back(token);
    } while (token.type != TokenType::END_OF_FILE);
    return tokens;
}
