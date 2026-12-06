#include "PostfixConverter.h"
#include <stack>

int PostfixConverter::priority(TokenType type) const {
    switch (type) {
        case TokenType::Plus:
        case TokenType::Minus:
            return 1;

        case TokenType::Multiply:
        case TokenType::Divide:
            return 2;

        case TokenType::UnaryPlus:
        case TokenType::UnaryMinus:
            return 3;

        case TokenType::Power:
            return 4;

        default:
            return 0;
    }
}

std::vector<Token> PostfixConverter::convert(const std::vector<Token>& tokens) const {
    std::vector<Token> postfix;
    std::stack<Token> operators;
    std::stack<std::size_t> argumentCounts;

    for (std::size_t i = 0; i < tokens.size(); i++) {
        const Token& token = tokens[i];

        switch (token.type) {
            case TokenType::Number:
            case TokenType::Variable:
                postfix.push_back(token);
                break;

            case TokenType::Function:
                operators.push(token);
                break;

            case TokenType::LeftParen:
                operators.push(token);
                argumentCounts.push(1);
                break;

            case TokenType::Comma:
                while (operators.top().type != TokenType::LeftParen) {
                    postfix.push_back(operators.top());
                    operators.pop();
                }

                argumentCounts.top()++;
                break;

            case TokenType::RightParen:
                while (operators.top().type != TokenType::LeftParen) {
                    postfix.push_back(operators.top());
                    operators.pop();
                }

                operators.pop();

                if (!operators.empty() and
                    operators.top().type == TokenType::Function) {

                    Token function = operators.top();
                    function.argumentCount = argumentCounts.top();

                    postfix.push_back(function);
                    operators.pop();
                }

                argumentCounts.pop();
                break;

            case TokenType::UnaryPlus:
            case TokenType::UnaryMinus: {
                Token unaryToken = token;
                unaryToken.lexeme = "u" + token.lexeme;
                operators.push(unaryToken);
                break;
            }

            case TokenType::Plus:
            case TokenType::Minus:
            case TokenType::Multiply:
            case TokenType::Divide:
            case TokenType::Power:
                while (!operators.empty() and
                       operators.top().type != TokenType::LeftParen) {
                    int topPriority = priority(operators.top().type);
                    int currentPriority = priority(token.type);

                    if (topPriority > currentPriority or
                        (topPriority == currentPriority and
                         token.type != TokenType::Power)) {
                        postfix.push_back(operators.top());
                        operators.pop();
                    }
                    else {
                        break;
                    }
                }

                operators.push(token);
                break;

            default:
                break;
        }
    }

    while (!operators.empty()) {
        postfix.push_back(operators.top());
        operators.pop();
    }

    return postfix;
}