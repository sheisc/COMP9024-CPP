#ifndef LEX_HPP
#define LEX_HPP
#include <cstdio>
#include <string>

// Max length of an identifier (e.g., a function or variable name)
constexpr int MAX_ID_LEN = 127;

// token value
struct Value {
    // name for id, e.g, "year"
    std::string name;
    // value of an integer, e.g., 2024
    long numVal = 0;
};

// Different token kinds are defined in tokens.txt
// (an "X-macro": the same list is expanded into an enum and into a name table)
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

// Define a function pointer type
using NEXT_CHAR_FUNC = int (*)();

// end of file
constexpr int SCC_EOF = -1;

// declaration of a global variable
extern Token curToken;

Token GetToken();

// Read the next token from the input file and save it in the global variable curToken.
inline void NEXT_TOKEN() { curToken = GetToken(); }

const char *GetTokenName(TokenKind tk);
void InitLexer(NEXT_CHAR_FUNC next);

// A structure for describing the input/output file information.
struct SccIOFileInfo {
    // e.g., "./tests/Factorial.scc"
    std::string inputFileName;
    // current line in the open sccSrcFile (e.g., "./tests/Factorial.scc")
    int curLine = 0;
    // e.g., sccSrcFile = fopen("./tests/Factorial.scc", "r")
    FILE *sccSrcFile = nullptr;
    // sccAssemblyFile = fopen("./tests/Factorial.scc.s", "w")
    FILE *sccAssemblyFile = nullptr;
};

SccIOFileInfo &GetSccIOFileInfo();

#endif
