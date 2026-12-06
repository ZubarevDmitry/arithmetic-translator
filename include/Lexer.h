#pragma once

#include <string>
#include <vector>
#include "Token.h"


class Lexer {
public:
    std::vector<Token> tokenize(const std::string& str) const;
private:
    enum class NumberState {
        Start,
        Integer,
        Dot,
        Fraction,
        Error
    };
    static NumberState transition(NumberState state, char ch);
};