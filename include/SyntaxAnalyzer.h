#pragma once

#include <vector>
#include <string>
#include "Token.h"

class SyntaxAnalyzer {
public:
    void validate(const std::vector<Token>& tokens) const;
    std::string prepare(std::vector<Token>& tokens) const;

private:
    enum class State {
        ExpectOperand,
        ExpectOperator
    };
};