#include "Lexer.h"


NumberState transition(NumberState state, char ch) {
    bool isDigit = ((ch >= '0') and (ch <= '9'));
    switch (state) {
        case NumberState::Start:
            if (isDigit) {
                return NumberState::Integer;
            }
            return NumberState::Error;

        case NumberState::Integer:
            if (isDigit) {
                return NumberState::Integer;
            }
            if (ch == '.') {
                return NumberState::Dot;
            }
            return NumberState::Error;

        case NumberState::Dot:
            if (isDigit) {
                return NumberState::Fraction;
            }
            return NumberState::Error;

        case NumberState::Fraction:
            if (isDigit) {
                return NumberState::Fraction;
            }
            return NumberState::Error;

        case NumberState::Error:
            return NumberState::Error;
    }
    return NumberState::Error;
}


bool isValidNumber(const std::string& str) {
    NumberState state = NumberState::Start;
    for (std::size_t i = 0; i < str.size(); i++) {
        state = transition(state, str[i]);
        if (state == NumberState::Error) return false;
    }
    return (state == NumberState::Fraction) or (state == NumberState::Integer);
}

std::vector<Token> tokenize(const std::string& str) {
    return std::vector<Token>(0);
}