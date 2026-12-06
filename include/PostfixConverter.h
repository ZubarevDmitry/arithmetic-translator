#pragma once

#include <vector>
#include "Token.h"

class PostfixConverter {
public:
    std::vector<Token> convert(const std::vector<Token>& tokens) const;

private:
    int priority(TokenType type) const;
};