#include <iostream>
#include <vector>
#include "Token.h"

int main() {
    Token token0 = {TokenType::Number, 12.5, "12.5", 0};
    Token token1 = {TokenType::Plus, 0.0, "+", 4};
    Token token2 = {TokenType::Number, 7, "7", 5};
    std::vector<Token> tokens = {token0, token1, token2};
    for (const Token& token : tokens) {
        std::cout << token.lexeme << std::endl;
    }
    return 0;
}