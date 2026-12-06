#include "SyntaxAnalyzer.h"
#include <stdexcept>

void SyntaxAnalyzer::validate(const std::vector<Token>& tokens) const {
    State state = State::ExpectOperand;
    std::size_t depth = 0;

    if (tokens.empty()) {
        throw std::runtime_error("Syntax error: empty expression");
    }

    for (std::size_t i = 0; i < tokens.size(); i++) {
        TokenType type = tokens[i].type;

        bool isOperator = (
            type == TokenType::Plus or
            type == TokenType::Minus or
            type == TokenType::Multiply or
            type == TokenType::Divide or
            type == TokenType::Power
        );

        switch (state) {
            case State::ExpectOperand:
                if (type == TokenType::Number or
                    type == TokenType::Variable) {
                    state = State::ExpectOperator;
                }
                else if (type == TokenType::LeftParen) {
                    depth++;
                }
                else if (type == TokenType::UnaryPlus or
                         type == TokenType::UnaryMinus) {
                    state = State::ExpectOperand;
                }
                else {
                    throw std::runtime_error(
                        "Syntax error: expected operand at position " +
                        std::to_string(tokens[i].position + 1)
                    );
                }
                break;

            case State::ExpectOperator:
                if (isOperator) {
                    state = State::ExpectOperand;
                }
                else if (type == TokenType::RightParen) {
                    if (depth == 0) {
                        throw std::runtime_error(
                            "Syntax error: unexpected closing parenthesis"
                        );
                    }
                    depth--;
                }
                else {
                    throw std::runtime_error(
                        "Syntax error: expected operator at position " +
                        std::to_string(tokens[i].position + 1)
                    );
                }
                break;
        }
    }

    if (depth != 0) {
        throw std::runtime_error("Syntax error: unclosed parenthesis");
    }

    if (state != State::ExpectOperator) {
        throw std::runtime_error("Syntax error: missing operand");
    }
}

std::string SyntaxAnalyzer::prepare(std::vector<Token>& tokens) const {
    std::string variableName;

    if (tokens.size() >= 2 and
        tokens[0].type == TokenType::Variable and
        tokens[1].type == TokenType::Assign) {

        variableName = tokens[0].lexeme;
        tokens.erase(tokens.begin(), tokens.begin() + 2);
    }

    validate(tokens);

    return variableName;
}
