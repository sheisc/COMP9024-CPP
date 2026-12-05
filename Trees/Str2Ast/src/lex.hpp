#ifndef LEX_HPP
#define LEX_HPP
#include <cstdio>
#include <string>

// Max length of an identifier (e.g., a function or variable name)
constexpr int MAX_ID_LEN = 127;

// token value
struct Value {
    // e.g, "year", "t0", "t1", "+", "-", "*", "/", "(", ")", ...
    std::string name;
    // value of an integer, e.g., 2024
    long numVal = 0;
};

/*

An enum class is a scoped, strongly-typed enumeration where users can assign names to
constant integers. Using enums makes it easier for programmers to learn,
understand, and maintain the program.

enum class TokenKind {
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
// Different token kinds are defined in tokens.txt (an "X-macro" list)
enum class TokenKind {
#define TOKEN(kind, name) kind,
#include "tokens.txt"
#undef TOKEN
};

// A token is like an English word.
// But a token = (token kind, token value)
// For example, 300 and 400 are of the same token kind (i.e., TK_NUM),
// but with different values.
struct Token {
    TokenKind kind = TokenKind::TK_NA;
    Value value;
};

// Define a function pointer type
using NEXT_CHAR_FUNC = int (*)();

// declaration of a global variable
extern Token curToken;

// Read the next token from the input file and save it in the global variable
// curToken.
#define NEXT_TOKEN                                                             \
    do {                                                                       \
        curToken = GetToken();                                                 \
    } while (0)

Token GetToken();

const char *GetTokenName(TokenKind tk);

void InitLexer(NEXT_CHAR_FUNC next);

void Expect(TokenKind tk);

#endif
