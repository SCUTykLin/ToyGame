//
// Created by Administrator on 2026/12/1.
//

#ifndef TOYPROJECTS_Interpreter_v3_TOKENIZER_H
#define TOYPROJECTS_Interpreter_v3_TOKENIZER_H

#include <vector>
#include <string>

namespace C_PLUSPLUS_V3::simpleparser {

    enum TokenType {
        WHITESPACE,
        IDENTIFIER,
        INTEGER_LITERAL,
        STRING_LITERAL,
        OPERATOR
    };

    class Token {
    public:

    };

    class Tokenizer {
    public:
        std::vector<Token> parse(const std::string& inProgram);
    };
}

#endif //TOYPROJECTS_Interpreter_v3_TOKENIZER_H
