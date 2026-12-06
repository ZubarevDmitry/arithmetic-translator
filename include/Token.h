#pragma once

#include <string>
#include <cstddef>

enum class TokenType {
    Number,
    Variable,
    Function,
    Plus,
    Minus,
    Multiply,
    Divide,
    Power,
    UnaryPlus,
    UnaryMinus,
    Assign,
    LeftParen,
    RightParen,
    Comma
};

struct Token {
    TokenType type;
    double value;
    std::string lexeme;
    std::size_t position;
    std::size_t argumentCount = 0;
};