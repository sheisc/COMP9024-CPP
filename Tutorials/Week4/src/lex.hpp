#ifndef LEX_HPP
#define LEX_HPP
#include <cstdio>
#include <functional>
#include <string>

// token value
struct Value {
    // e.g, "year", "t0", "t1", "+", "-", "*", "/", "(", ")", ...
    std::string name;
    // value of an integer, e.g., 2024
    long numVal = 0;
};

/*

In C/C++, an Enum/Enumeration is a custom data type where users can assign names to
constant integers. Using enums makes it easier for programmers to learn,
understand, and maintain the program.

enum TokenKind {
    TK_NA,    // 0     By default, the first item has the value 0. Here, NA stands for Not Available.
    TK_ADD,   // 1
    TK_SUB,   // 2
    TK_MUL,
    TK_DIV,
    TK_NUM,
    TK_LPAREN,
    TK_RPAREN,
    TK_EOF,
};

 */
// Different token kinds are defined in tokens.txt
enum TokenKind {
#define TOKEN(kind, name) kind,
#include "tokens.txt"
#undef TOKEN
};

// A token is like an English word.
// But a token = (token kind, token value)
// For example, 300 and 400 are of the same token kind (i.e., TK_NUM),
// but with different values.
struct Token {
    TokenKind kind = TK_NA;
    Value value;
};

// A callable type for getting the next char (a function pointer, a lambda, ...)
using NEXT_CHAR_FUNC = std::function<int()>;

// declaration of a global variable
extern Token curToken;

Token GetToken();

// Read the next token from the input file and save it in the global variable
// curToken.
// (In C, this was the macro NEXT_TOKEN; an inline function is preferred in C++.)
inline void NEXT_TOKEN() {
    curToken = GetToken();
}

const char *GetTokenName(TokenKind tk);

void InitLexer(NEXT_CHAR_FUNC next);

void Expect(TokenKind tk);

#endif
