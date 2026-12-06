#pragma once

#include <vector>
#include <map>
#include "Token.h"

class Evaluator {
public:
    double evaluate(
        const std::vector<Token>& postfix,
        const std::map<std::string, double>& variables = {}
    ) const;
};