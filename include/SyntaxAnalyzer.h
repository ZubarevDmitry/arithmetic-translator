#pragma once

#include <vector>
#include "Token.h"

class SyntaxAnalyzer {
public:
    void validate(const std::vector<Token>& tokens) const;

private:
    enum class State {
        ExpectOperand,
        ExpectOperator
    };
};