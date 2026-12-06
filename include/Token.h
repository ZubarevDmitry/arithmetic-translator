#pragma once

#include <string>
#include <cstddef>

enum class TokenType {
    Number,
    Plus,
    Minus,
    Multiply,
    Divide,
    Power,
    LeftParen,
    RightParen
};

struct Token {
    TokenType type;
    double value;
    std::string lexeme;
    std::size_t position;
};