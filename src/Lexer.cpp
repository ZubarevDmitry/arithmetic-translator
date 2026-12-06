#include "Lexer.h"
#include <stdexcept>
#include <sstream>
#include <locale>
#include <cmath>
#include <map>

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

static const std::map<std::string, double> constants = {
    {"PI", 3.141592653589793},
    {"E", 2.718281828459045},
    {"F", 1.618033988749895}
};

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

        bool isLetter = (
            (ch >= 'A' and ch <= 'Z') or
            (ch >= 'a' and ch <= 'z')
        );

        if (isLetter) {
            std::size_t startPosition = position;
            std::string name;

            while (position < str.size()) {
                char current = str[position];

                bool isNameSymbol = (
                    (current >= 'A' and current <= 'Z') or
                    (current >= 'a' and current <= 'z') or
                    (current >= '0' and current <= '9') or
                    current == '_'
                );

                if (!isNameSymbol) {
                    break;
                }

                name += current;
                position++;
            }

            if (constants.count(name) != 0) {
                tokens.push_back({
                    TokenType::Number,
                    constants.at(name),
                    name,
                    startPosition
                });
            }
            else if (name == "exp" or
                     name == "log" or
                     name == "pow" or
                     name == "min" or
                     name == "max" or
                     name == "sum") {

                tokens.push_back({
                    TokenType::Function, 0.0, name, startPosition
                });
            }
            else {
                tokens.push_back({
                    TokenType::Variable,
                    0.0,
                    name,
                    startPosition
                });
            }

            continue;
        }

        bool isUnary = (
            tokens.empty() or
            (tokens.back().type != TokenType::Number and
             tokens.back().type != TokenType::Variable and
             tokens.back().type != TokenType::RightParen)
        );

        switch (ch) {
            case '+':
                if (isUnary) {
                    tokens.push_back({TokenType::UnaryPlus, 0.0, "+", position});
                }
                else {
                    tokens.push_back({TokenType::Plus, 0.0, "+", position});
                }
                break;

            case '-':
                if (isUnary) {
                    tokens.push_back({TokenType::UnaryMinus, 0.0, "-", position});
                }
                else {
                    tokens.push_back({TokenType::Minus, 0.0, "-", position});
                }
                break;

            case '*':
                tokens.push_back({TokenType::Multiply, 0.0, "*", position});
                break;

            case '/':
                tokens.push_back({TokenType::Divide, 0.0, "/", position});
                break;

            case '^':
                tokens.push_back({TokenType::Power, 0.0, "^", position});
                break;

            case '=':
                tokens.push_back({TokenType::Assign, 0.0, "=", position});
                break;

            case '(':
                tokens.push_back({TokenType::LeftParen, 0.0, "(", position});
                break;

            case ')':
                tokens.push_back({TokenType::RightParen, 0.0, ")", position});
                break;

            case ',':
                tokens.push_back({TokenType::Comma, 0.0, ",", position});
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
