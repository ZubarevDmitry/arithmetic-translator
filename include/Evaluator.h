#pragma once

#include <vector>
#include "Token.h"

class Evaluator {
public:
    double evaluate(const std::vector<Token>& postfix) const;
};