#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <iomanip>
#include <map>
#include <sstream>
#include <locale>
#include <cmath>
#include <stdexcept>

#include "Lexer.h"
#include "SyntaxAnalyzer.h"
#include "PostfixConverter.h"
#include "Evaluator.h"

void printTokens(const std::vector<Token>& tokens) {
    for (std::size_t i = 0; i < tokens.size(); i++) {
        if (i != 0) {
            std::cout << " ";
        }
        std::cout << tokens[i].lexeme;
    }
    std::cout << std::endl;
}

int main() {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::map<std::string, double> savedVariables;
    std::string expression;

    std::cout << "Arithmetic Translator (exit to quit)" << std::endl;

    while (std::cout << ">>> " and
           std::getline(std::cin, expression)) {

        if (expression == "exit") break;

        try {
            std::vector<Token> tokens = lexer.tokenize(expression);

            std::cout << "Tokens: ";
            printTokens(tokens);

            std::string variableName = syntaxAnalyzer.prepare(tokens);

            std::vector<Token> postfix = converter.convert(tokens);

            std::cout << "Postfix: ";
            printTokens(postfix);

            std::map<std::string, double> variables = savedVariables;

            for (std::size_t i = 0; i < tokens.size(); i++) {
                const Token& token = tokens[i];

                if (token.type == TokenType::Variable and
                    variables.count(token.lexeme) == 0) {

                    std::string input;
                    double value;

                    std::cout << token.lexeme << " = ";

                    if (!std::getline(std::cin, input)) {
                        return 0;
                    }

                    std::istringstream stream(input);
                    stream.imbue(std::locale::classic());

                    if (!(stream >> value) or !std::isfinite(value)) {
                        throw std::runtime_error("Invalid variable value");
                    }

                    stream >> std::ws;

                    if (!stream.eof()) {
                        throw std::runtime_error("Invalid variable value");
                    }

                    variables[token.lexeme] = value;
                }
            }

            double result = evaluator.evaluate(postfix, variables);

            if (!variableName.empty()) {
                savedVariables[variableName] = result;
            }

            std::cout << "Result: " << std::setprecision(15) << result << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }

    return 0;
}