#include "lex.hpp"
#include "error.hpp"
#include <cctype>
#include <cstdio>
#include <cstring>
#include <iterator>   // std::size()

static int defaultNextChar();

static int curChar = ' ';

static NEXT_CHAR_FUNC NextChar = defaultNextChar;

/*
    Run the following command and
    take a look at the output (i.e., src/lex.ii) of the C++ preprocessor.
  
    Tutorials/Week4$ g++ -E src/lex.cpp -o src/lex.ii
  
 */
static const char *tokenNames[] = {
#define TOKEN(kind, name) name,
#include "tokens.txt"
#undef TOKEN
};

Token curToken;

////////////////////////////////////////////////////////////////////////

// Test whether ch is a white space character
static bool IsWhiteSpace(int ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

// Default function for get next char.
static int defaultNextChar() { return EOF; }

// Get the token kind for a single character such as '+', '-' , '*', '/'
// See tokens.txt and the macro TOKEN()
static TokenKind GetTokenKindOfChar(int ch) {
    for (size_t i = 0; i < std::size(tokenNames); i++) {
        if ((strlen(tokenNames[i]) == 1) && (tokenNames[i][0] == ch)) {
            return static_cast<TokenKind>(i);
        }
    }
    return TokenKind::TK_NA;
}

// Get the token name of a token kind
const char *GetTokenName(TokenKind tk) { return tokenNames[static_cast<int>(tk)]; }

void Expect(TokenKind tk) {
    if (curToken.kind == tk) {
        NEXT_TOKEN;
    } else {
        Error("\"%s\" expected", GetTokenName(tk));
    }
}

// Get a token (like an English word, but a token consists of a kind and a
// value.)
Token GetToken() {
    Token token;

    // skip white space
    while (IsWhiteSpace(curChar)) {
        curChar = NextChar();
    }

    if (curChar == EOF) { // end of file
        token.kind = TokenKind::TK_EOF;
    } else if (isdigit(curChar)) { // number
        // FIXME:
        // checking integer overflow;
        long numVal = 0;
        token.kind = TokenKind::TK_NUM;
        do {
            numVal = numVal * 10 + (curChar - '0');
            curChar = NextChar();
        } while (isdigit(curChar));
        token.value.numVal = numVal;
        token.value.name = std::to_string(numVal);
    } else { // '+','-','*','/'
        token.kind = GetTokenKindOfChar(curChar);
        if (token.kind != TokenKind::TK_NA) {
            token.value.name = std::string(1, static_cast<char>(curChar));
            curChar = NextChar();
        } else {
            Error("Out of our alphabet: char '%c' or \'0x%x\'", curChar,
                  curChar);
        }
    }
    return token;
}

// Init our scanner
void InitLexer(NEXT_CHAR_FUNC next) {
    if (next) {
        NextChar = next;
    }
}
