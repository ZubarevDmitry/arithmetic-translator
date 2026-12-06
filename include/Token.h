#pragma once

#include <string>
#include <cstddef>

enum class TokenType {
    Number,
    Variable,
    Plus,
    Minus,
    Multiply,
    Divide,
    Power,
    UnaryPlus,
    UnaryMinus,
    Assign,
    LeftParen,
    RightParen
};

struct Token {
    TokenType type;
    double value;
    std::string lexeme;
    std::size_t position;
};