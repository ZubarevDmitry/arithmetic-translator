#include <iostream>
#include <vector>
#include "Token.h"
#include "Lexer.h"

int main() {
    std::vector<std::string> numbers = {
        "123",
        "123.45",
        "0",
        "0.5",
        "0123.0",
        "123.",
        ".123",
        "1.2.3",
        "12a",
        ""
    };
    for (const std::string& number : numbers) {
        std::cout << number << " " << bool(isValidNumber(number)) << std::endl;
    }
    return 0;
}