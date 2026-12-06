#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>
#include <map>

#include "Lexer.h"
#include "SyntaxAnalyzer.h"
#include "PostfixConverter.h"
#include "Evaluator.h"


TEST(LexerTest, TokenFields) {
    Lexer lexer;

    std::vector<Token> tokens = lexer.tokenize("12.5 + 7");

    ASSERT_EQ(tokens.size(), 3);

    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_EQ(tokens[0].lexeme, "12.5");
    EXPECT_DOUBLE_EQ(tokens[0].value, 12.5);
    EXPECT_EQ(tokens[0].position, 0);

    EXPECT_EQ(tokens[1].type, TokenType::Plus);
    EXPECT_EQ(tokens[1].position, 5);

    EXPECT_EQ(tokens[2].type, TokenType::Number);
    EXPECT_DOUBLE_EQ(tokens[2].value, 7);
    EXPECT_EQ(tokens[2].position, 7);
}


TEST(LexerTest, InvalidNumbers) {
    Lexer lexer;

    std::vector<std::string> expressions = {
        "1.", ".0", "1.0.0"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        EXPECT_THROW(
            lexer.tokenize(expressions[i]),
            std::runtime_error
        );
    }
}


TEST(LexerTest, UnknownSymbol) {
    Lexer lexer;

    EXPECT_THROW(
        lexer.tokenize("2@3"),
        std::runtime_error
    );
}


TEST(SyntaxTest, CorrectExpressions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "2+3", "((2+3)*4)", "123.45", "0"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_NO_THROW(syntaxAnalyzer.validate(tokens));
    }
}


TEST(SyntaxTest, IncorrectExpressions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "2+*3", "2+", "1 2",
        "2(3)", "()", "(2+3", "2+3)", ""
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_THROW(
            syntaxAnalyzer.validate(tokens),
            std::runtime_error
        );
    }
}


TEST(TranslatorTest, CorrectExpressions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    struct Test {
        std::string expression;
        std::string postfix;
        double result;
    };

    std::vector<Test> tests = {
        {"0", "0", 0},
        {"23.5+2*(8+1)", "23.5 2 8 1 + * +", 41.5},
        {"2+3*(4-1)", "2 3 4 1 - * +", 11},
        {"((2+3)+4)/3", "2 3 + 4 + 3 /", 3},
        {"12-3-2", "12 3 - 2 -", 7},
        {"24/6/2", "24 6 / 2 /", 2},
        {"3/2", "3 2 /", 1.5},
        {"0123.0", "0123.0", 123},
        {"00", "00", 0},
        {"2*PI", "2 PI *", 6.283185307179586},
        {"E/E", "E E /", 1},
        {"F+1", "F 1 +", 2.618033988749895}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        std::string actualPostfix;

        for (std::size_t j = 0; j < postfix.size(); j++) {
            if (j != 0) {
                actualPostfix += " ";
            }
            actualPostfix += postfix[j].lexeme;
        }

        EXPECT_EQ(actualPostfix, tests[i].postfix);

        double result = evaluator.evaluate(postfix);

        EXPECT_DOUBLE_EQ(result, tests[i].result);
    }
}


TEST(EvaluatorTest, DivisionByZero) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::vector<Token> tokens = lexer.tokenize("1/(2-2)");

    syntaxAnalyzer.validate(tokens);

    std::vector<Token> postfix = converter.convert(tokens);

    EXPECT_THROW(
        evaluator.evaluate(postfix),
        std::runtime_error
    );
}


TEST(EvaluatorTest, InvalidPostfix) {
    Lexer lexer;
    Evaluator evaluator;

    EXPECT_THROW(
        evaluator.evaluate(lexer.tokenize("2 +")),
        std::runtime_error
    );

    EXPECT_THROW(
        evaluator.evaluate(lexer.tokenize("2 3")),
        std::runtime_error
    );
}


TEST(LexerTest, Constants) {
    Lexer lexer;

    std::vector<Token> tokens = lexer.tokenize("PI+E+F");

    ASSERT_EQ(tokens.size(), 5);

    EXPECT_EQ(tokens[0].type, TokenType::Number);
    EXPECT_EQ(tokens[0].lexeme, "PI");

    EXPECT_DOUBLE_EQ(tokens[0].value, 3.141592653589793);
    EXPECT_DOUBLE_EQ(tokens[2].value, 2.718281828459045);
    EXPECT_DOUBLE_EQ(tokens[4].value, 1.618033988749895);
}


TEST(LexerTest, Variables) {
    Lexer lexer;

    std::vector<Token> tokens = lexer.tokenize("abc+PI2");

    ASSERT_EQ(tokens.size(), 3);

    EXPECT_EQ(tokens[0].type, TokenType::Variable);
    EXPECT_EQ(tokens[0].lexeme, "abc");

    EXPECT_EQ(tokens[2].type, TokenType::Variable);
    EXPECT_EQ(tokens[2].lexeme, "PI2");
}


TEST(TranslatorTest, Power) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    struct Test {
        std::string expression;
        std::string postfix;
        double result;
    };

    std::vector<Test> tests = {
        {"2^3", "2 3 ^", 8},
        {"2^3^2", "2 3 2 ^ ^", 512},
        {"(2^3)^2", "2 3 ^ 2 ^", 64},
        {"2*3^2", "2 3 2 ^ *", 18},
        {"2+3^2", "2 3 2 ^ +", 11},
        {"9^0.5", "9 0.5 ^", 3},
        {"2^0", "2 0 ^", 1},
        {"(0-2)^3", "0 2 - 3 ^", -8}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        std::string actualPostfix;

        for (std::size_t j = 0; j < postfix.size(); j++) {
            if (j != 0) {
                actualPostfix += " ";
            }
            actualPostfix += postfix[j].lexeme;
        }

        EXPECT_EQ(actualPostfix, tests[i].postfix);

        double result = evaluator.evaluate(postfix);

        EXPECT_DOUBLE_EQ(result, tests[i].result);
    }
}


TEST(EvaluatorTest, InvalidPower) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::vector<Token> tokens = lexer.tokenize("(0-2)^0.5");

    syntaxAnalyzer.validate(tokens);

    std::vector<Token> postfix = converter.convert(tokens);

    EXPECT_THROW(
        evaluator.evaluate(postfix),
        std::runtime_error
    );
}


TEST(TranslatorTest, UnaryOperators) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    struct Test {
        std::string expression;
        std::string postfix;
        double result;
    };

    std::vector<Test> tests = {
        {"-2", "2 u-", -2},
        {"+2", "2 u+", 2},
        {"--2", "2 u- u-", 2},
        {"2+-3", "2 3 u- +", -1},
        {"2--3", "2 3 u- -", 5},
        {"2*-3", "2 3 u- *", -6},
        {"-(2+3)", "2 3 + u-", -5},
        {"-2^2", "2 2 ^ u-", -4},
        {"(-2)^2", "2 u- 2 ^", 4},
        {"2^-2", "2 2 u- ^", 0.25},
        {"2^-3^2", "2 3 2 ^ u- ^", 0.001953125}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        std::string actualPostfix;

        for (std::size_t j = 0; j < postfix.size(); j++) {
            if (j != 0) {
                actualPostfix += " ";
            }
            actualPostfix += postfix[j].lexeme;
        }

        EXPECT_EQ(actualPostfix, tests[i].postfix);

        double result = evaluator.evaluate(postfix);

        EXPECT_DOUBLE_EQ(result, tests[i].result);
    }
}


TEST(SyntaxTest, InvalidUnaryOperators) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "-", "+", "2+-", "(-)", "2*-", "-*2"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_THROW(
            syntaxAnalyzer.validate(tokens),
            std::runtime_error
        );
    }
}


TEST(TranslatorTest, Variables) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::map<std::string, double> variables = {
        {"a", 5},
        {"b", 2}
    };

    struct Test {
        std::string expression;
        double result;
    };

    std::vector<Test> tests = {
        {"2*a+3", 13},
        {"a+a", 10},
        {"a-b", 3},
        {"a*b", 10},
        {"a^b", 25},
        {"-a", -5},
        {"-(a+b)", -7},
        {"a/b", 2.5},
        {"PI*a", 15.707963267948965}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        EXPECT_DOUBLE_EQ(
            evaluator.evaluate(postfix, variables),
            tests[i].result
        );
    }
}


TEST(EvaluatorTest, UndefinedVariable) {
    Lexer lexer;
    Evaluator evaluator;

    EXPECT_THROW(
        evaluator.evaluate(lexer.tokenize("a")),
        std::runtime_error
    );
}


TEST(TranslatorTest, Assignment) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::map<std::string, double> variables;

    struct Test {
        std::string expression;
        std::string variableName;
        double result;
    };

    std::vector<Test> tests = {
        {"a=2+3", "a", 5},
        {"b=a*2", "b", 10},
        {"a+b", "", 15},
        {"a=a+1", "a", 6},
        {"a", "", 6},
        {"b", "", 10},
        {"c=-2^2", "c", -4},
        {"c+a", "", 2}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        std::string variableName = syntaxAnalyzer.prepare(tokens);

        EXPECT_EQ(variableName, tests[i].variableName);

        std::vector<Token> postfix = converter.convert(tokens);

        double result = evaluator.evaluate(postfix, variables);

        EXPECT_DOUBLE_EQ(result, tests[i].result);

        if (!variableName.empty()) {
            variables[variableName] = result;
        }
    }
}


TEST(SyntaxTest, InvalidAssignment) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "5=3",
        "PI=3",
        "E=2",
        "F=1",
        "a=",
        "=3",
        "a=b=3",
        "a+b=3",
        "(a)=3",
        "a=(b=3)",
        "a==3"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_THROW(
            syntaxAnalyzer.prepare(tokens),
            std::runtime_error
        );
    }
}


TEST(TranslatorTest, Functions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    struct Test {
        std::string expression;
        std::string postfix;
        double result;
    };

    std::vector<Test> tests = {
        {"exp(0)", "0 exp", 1},
        {"log(E)", "E log", 1},
        {"pow(2,3)", "2 3 pow", 8},
        {"pow(2,pow(3,2))", "2 3 2 pow pow", 512},
        {"pow(2+1,2)", "2 1 + 2 pow", 9},
        {"2*pow(3,2)", "2 3 2 pow *", 18},
        {"log(exp(2))", "2 exp log", 2},
        {"pow(2,-3)", "2 3 u- pow", 0.125},
        {"-exp(0)", "0 exp u-", -1},
        {"pow(2,3)^2", "2 3 pow 2 ^", 64}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        std::string actualPostfix;

        for (std::size_t j = 0; j < postfix.size(); j++) {
            if (j != 0) {
                actualPostfix += " ";
            }
            actualPostfix += postfix[j].lexeme;
        }

        EXPECT_EQ(actualPostfix, tests[i].postfix);

        EXPECT_DOUBLE_EQ(
            evaluator.evaluate(postfix),
            tests[i].result
        );
    }
}


TEST(SyntaxTest, InvalidFunctionCalls) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "exp",
        "exp()",
        "pow(,2)",
        "pow(2,)",
        "pow(2,,3)",
        "(2,3)",
        "2,3",
        "pow((2,3),4)",
        "exp(2",
        "abc(2)"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_THROW(
            syntaxAnalyzer.validate(tokens),
            std::runtime_error
        );
    }
}


TEST(EvaluatorTest, InvalidFunctionArguments) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    std::vector<std::string> expressions = {
        "exp(1,2)",
        "log(1,2)",
        "pow(2)",
        "pow(2,3,4)",
        "log(0)",
        "log(-1)",
        "pow(-2,0.5)",
        "exp(1000)"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        EXPECT_THROW(
            evaluator.evaluate(postfix),
            std::runtime_error
        );
    }
}


TEST(TranslatorTest, VariableArityFunctions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;
    PostfixConverter converter;
    Evaluator evaluator;

    struct Test {
        std::string expression;
        double result;
    };

    std::vector<Test> tests = {
        {"min(3,5,1)", 1},
        {"max(3,5,1)", 5},
        {"sum(3,5,1)", 9},
        {"min(5)", 5},
        {"max(5)", 5},
        {"sum(5)", 5},
        {"max(-3,-5,-1)", -1},
        {"min(-3,-5,-1)", -5},
        {"sum(1,2,3,4,5)", 15},
        {"sum(2+3,4*2,1)", 14},
        {"max(min(2,3),sum(1,2,3))", 6},
        {"sum(pow(2,3),exp(0),log(E))", 10},
        {"2*sum(1,2,3)", 12},
        {"-max(1,2,3)", -3}
    };

    for (std::size_t i = 0; i < tests.size(); i++) {
        SCOPED_TRACE(tests[i].expression);

        std::vector<Token> tokens = lexer.tokenize(tests[i].expression);

        syntaxAnalyzer.validate(tokens);

        std::vector<Token> postfix = converter.convert(tokens);

        EXPECT_DOUBLE_EQ(
            evaluator.evaluate(postfix),
            tests[i].result
        );
    }
}


TEST(SyntaxTest, InvalidVariableArityFunctions) {
    Lexer lexer;
    SyntaxAnalyzer syntaxAnalyzer;

    std::vector<std::string> expressions = {
        "min()",
        "max()",
        "sum()",
        "sum(1,,2)",
        "min(,2)",
        "max(2,)"
    };

    for (std::size_t i = 0; i < expressions.size(); i++) {
        SCOPED_TRACE(expressions[i]);

        std::vector<Token> tokens = lexer.tokenize(expressions[i]);

        EXPECT_THROW(
            syntaxAnalyzer.validate(tokens),
            std::runtime_error
        );
    }
}
