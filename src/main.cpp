#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include "Lexer.h"
#include "SyntaxAnalyzer.h"

void printTokens(const std::vector<Token>& tokens) {
    for (const Token& token : tokens) {
        std::cout << token.lexeme << " ";
    }
    std::cout << std::endl;
}

int main() {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    std::string expression;

    while (std::cout << ">>> " and
           std::getline(std::cin, expression)) {

        if (expression == "exit") break;

        try {
            std::vector<Token> tokens = lexer.tokenize(expression);

            std::cout << "Tokens: ";
            printTokens(tokens);

            syntaxAnalyzer.validate(tokens);

            std::cout << "Syntax: OK" << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }

    return 0;
}