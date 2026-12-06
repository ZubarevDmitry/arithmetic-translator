#include "Evaluator.h"
#include <stack>
#include <stdexcept>
#include <cmath>

double Evaluator::evaluate(
    const std::vector<Token>& postfix,
    const std::map<std::string, double>& variables
) const {
    std::stack<double> values;

    for (std::size_t i = 0; i < postfix.size(); i++) {
        const Token& token = postfix[i];

        if (token.type == TokenType::Number) {
            values.push(token.value);
            continue;
        }

        if (token.type == TokenType::Variable) {
            if (variables.count(token.lexeme) == 0) {
                throw std::runtime_error(
                    "Evaluation error: undefined variable " + token.lexeme
                );
            }

            values.push(variables.at(token.lexeme));
            continue;
        }

        if (token.type == TokenType::UnaryPlus or
            token.type == TokenType::UnaryMinus) {

            if (values.empty()) {
                throw std::runtime_error("Evaluation error: missing operand");
            }

            double value = values.top();
            values.pop();

            if (token.type == TokenType::UnaryMinus) {
                value = -value;
            }

            values.push(value);
            continue;
        }

        if (token.type == TokenType::Function) {
            if (token.lexeme == "min" or
                token.lexeme == "max" or
                token.lexeme == "sum") {

                if (token.argumentCount == 0 or
                    values.size() < token.argumentCount) {
                    throw std::runtime_error(
                        "Evaluation error: invalid number of arguments"
                    );
                }

                std::vector<double> arguments(token.argumentCount);

                for (std::size_t j = token.argumentCount; j > 0; j--) {
                    arguments[j - 1] = values.top();
                    values.pop();
                }

                double result = arguments[0];

                for (std::size_t j = 1; j < arguments.size(); j++) {
                    if (token.lexeme == "sum") {
                        result += arguments[j];
                    }
                    else if (token.lexeme == "min" and arguments[j] < result) {
                        result = arguments[j];
                    }
                    else if (token.lexeme == "max" and arguments[j] > result) {
                        result = arguments[j];
                    }
                }

                if (!std::isfinite(result)) {
                    throw std::runtime_error(
                        "Evaluation error: non-finite result"
                    );
                }

                values.push(result);
                continue;
            }

            std::size_t expectedCount = 1;

            if (token.lexeme == "pow") {
                expectedCount = 2;
            }

            if (token.argumentCount != expectedCount) {
                throw std::runtime_error(
                    "Evaluation error: wrong number of arguments"
                );
            }

            if (values.size() < expectedCount) {
                throw std::runtime_error(
                    "Evaluation error: not enough arguments"
                );
            }

            double result;

            if (token.lexeme == "pow") {
                double b = values.top();
                values.pop();

                double a = values.top();
                values.pop();

                result = std::pow(a, b);
            }
            else {
                double a = values.top();
                values.pop();

                if (token.lexeme == "exp") {
                    result = std::exp(a);
                }
                else if (token.lexeme == "log") {
                    result = std::log(a);
                }
                else {
                    throw std::runtime_error(
                        "Evaluation error: unknown function"
                    );
                }
            }

            if (!std::isfinite(result)) {
                throw std::runtime_error(
                    "Evaluation error: non-finite result"
                );
            }

            values.push(result);
            continue;
        }

        if (values.size() < 2) {
            throw std::runtime_error("Evaluation error: not enough operands");
        }

        double b = values.top();
        values.pop();

        double a = values.top();
        values.pop();

        double result;

        switch (token.type) {
            case TokenType::Plus:
                result = a + b;
                break;

            case TokenType::Minus:
                result = a - b;
                break;

            case TokenType::Multiply:
                result = a * b;
                break;

            case TokenType::Divide:
                if (b == 0) {
                    throw std::runtime_error("Evaluation error: division by zero");
                }
                result = a / b;
                break;

            case TokenType::Power:
                result = std::pow(a, b);
                break;

            default:
                throw std::runtime_error("Evaluation error: unknown operator");
        }

        if (!std::isfinite(result)) {
            throw std::runtime_error("Evaluation error: non-finite result");
        }

        values.push(result);
    }

    if (values.size() != 1) {
        throw std::runtime_error("Evaluation error: invalid postfix expression");
    }

    return values.top();
}