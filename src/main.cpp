#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <iomanip>

#include "Lexer.h"
#include "SyntaxAnalyzer.h"
#include "PostfixConverter.h"
#include "Evaluator.h"

void printTokens(const std::vector<Token>& tokens) {
    for (std::size_t i = 0; i < tokens.size(); i++) {
        std::cout << tokens[i].lexeme << " ";
    }
    std::cout << std::endl;
}

int main() {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::string expression;

    std::cout << "Arithmetic expression translator" << std::endl;
    std::cout << "Enter 'exit' to quit." << std::endl;

    while (std::cout << ">>> " and
           std::getline(std::cin, expression)) {

        if (expression == "exit") break;

        try {
            std::vector<Token> tokens = lexer.tokenize(expression);

            std::cout << "Tokens: ";
            printTokens(tokens);

            syntaxAnalyzer.validate(tokens);

            std::vector<Token> postfix = converter.convert(tokens);

            std::cout << "Postfix: ";
            printTokens(postfix);

            double result = evaluator.evaluate(postfix);

            std::cout << "Result: " << std::setprecision(15) << result << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }

    return 0;
}