#include "Lexer.h"
#include <stdexcept>
#include <sstream>
#include <locale>
#include <cmath>

Lexer::NumberState Lexer::transition(NumberState state, char ch) {
    bool isDigit = (ch >= '0') and (ch <= '9');

    switch (state) {
        case NumberState::Start:
            if (isDigit) return NumberState::Integer;
            return NumberState::Error;

        case NumberState::Integer:
            if (isDigit) return NumberState::Integer;
            if (ch == '.') return NumberState::Dot;
            return NumberState::Error;

        case NumberState::Dot:
            if (isDigit) return NumberState::Fraction;
            return NumberState::Error;

        case NumberState::Fraction:
            if (isDigit) return NumberState::Fraction;
            return NumberState::Error;

        case NumberState::Error:
            return NumberState::Error;
    }

    return NumberState::Error;
}

std::vector<Token> Lexer::tokenize(const std::string& str) const {
    std::vector<Token> tokens;
    std::size_t position = 0;

    while (position < str.size()) {
        char ch = str[position];
        bool isDigit = (ch >= '0') and (ch <= '9');

        if (ch == ' ' or ch == '\t') {
            position++;
            continue;
        }

        if (isDigit or ch == '.') {
            std::size_t startPosition = position;
            NumberState state = NumberState::Start;
            std::string buffer;

            while (position < str.size() and
                   ((str[position] >= '0' and str[position] <= '9')
                    or str[position] == '.')) {

                state = transition(state, str[position]);

                if (state == NumberState::Error) {
                    throw std::runtime_error(
                        "Lexical error: invalid number at position " +
                        std::to_string(position + 1)
                    );
                }

                buffer += str[position];
                position++;
            }

            if (state != NumberState::Integer and
                state != NumberState::Fraction) {
                throw std::runtime_error(
                    "Lexical error: incomplete number at position " +
                    std::to_string(position + 1)
                );
            }

            std::istringstream input(buffer);
            input.imbue(std::locale::classic());

            double value;

            if (!(input >> value) or !input.eof() or !std::isfinite(value)) {
                throw std::runtime_error(
                    "Lexical error: invalid numeric value at position " +
                    std::to_string(startPosition + 1)
                );
            }

            tokens.push_back({
                TokenType::Number, value, buffer, startPosition
            });

            continue;
        }

        switch (ch) {
            case '+':
                tokens.push_back({TokenType::Plus, 0.0, "+", position});
                break;

            case '-':
                tokens.push_back({TokenType::Minus, 0.0, "-", position});
                break;

            case '*':
                tokens.push_back({TokenType::Multiply, 0.0, "*", position});
                break;

            case '/':
                tokens.push_back({TokenType::Divide, 0.0, "/", position});
                break;

            case '(':
                tokens.push_back({TokenType::LeftParen, 0.0, "(", position});
                break;

            case ')':
                tokens.push_back({TokenType::RightParen, 0.0, ")", position});
                break;

            default:
                throw std::runtime_error(
                    "Lexical error: unknown symbol at position " +
                    std::to_string(position + 1)
                );
        }

        position++;
    }

    return tokens;
}
