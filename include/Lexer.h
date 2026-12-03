#pragma once

#include <iostream>
#include <vector>
#include "Token.h"


enum class NumberState {
    Start,
    Integer,
    Dot,
    Fraction,
    Error
};

NumberState transition(NumberState state, char ch);

bool isValidNumber(const std::string& str);

std::vector<Token> tokenize(const std::string& str);