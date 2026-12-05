#include "lex.hpp"
#include "error.hpp"
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>

struct KeywordInfo {
    TokenKind kind;
    const char *name;
};

static int defaultNextChar();

static SccIOFileInfo sccIOFileInfo; //  curLine is set in InitLexer()
static int curChar = ' ';
static NEXT_CHAR_FUNC NextChar = defaultNextChar;
// FIXME: consistency with tokens.txt
static const std::array<KeywordInfo, 8> keywords = {{{TK_INT, "long"},
                                                     {TK_IF, "if"},
                                                     {TK_ELSE, "else"},
                                                     {TK_WHILE, "while"},
                                                     {TK_INPUT, "input"},
                                                     {TK_OUTPUT, "output"},
                                                     {TK_RETURN, "return"},
                                                     {TK_DO, "do"}}};
static const char *tokenNames[] = {
#define TOKEN(kind, name) name,
#include "tokens.txt"
#undef TOKEN
};
Token curToken;

////////////////////////////////////////////////////////////////////////

/*
  If @id is a keyword in scc (see the keywords[] in lex.cpp)
    return its kind (such as TK_INT, TK_IF, TI_WHILE, ...)
  else
    @id is a TK_ID.
 */
static TokenKind GetKeywordKind(const std::string &id) {
    for (const KeywordInfo &kw : keywords) {
        if (id == kw.name) {
            return kw.kind;
        }
    }
    return TK_ID;
}

// Test whether ch is a white space character
static bool IsWhiteSpace(int ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

// Default function for get next char.
static int defaultNextChar() { return SCC_EOF; }

// Get the token kind for a single character such as '+', '-' , ...
// See tokens.txt and the macro TOKEN()
static TokenKind GetTokenKindOfChar(char ch) {
    int n = static_cast<int>(sizeof(tokenNames) / sizeof(tokenNames[0]));
    for (int i = 0; i < n; i++) {
        if ((std::strlen(tokenNames[i]) == 1) && (tokenNames[i][0] == ch)) {
            return static_cast<TokenKind>(i);
        }
    }
    return TK_NA;
}

SccIOFileInfo &GetSccIOFileInfo() { return sccIOFileInfo; }

// Get the token name of a token kind
const char *GetTokenName(TokenKind tk) { return tokenNames[tk]; }

// Get a token (like an English word, but a token consists of a kind and a value.)
Token GetToken() {
    Token token;
    int len = 0;
    // The C version uses 'goto TryAgain'; here a loop does the same job.
    for (;;) {
        // skip white space
        while (IsWhiteSpace(curChar)) {
            if (curChar == '\n') {
                sccIOFileInfo.curLine++;
            }
            curChar = NextChar();
        }
        if (curChar == SCC_EOF) {
            token.kind = TK_EOF;
        } else if (std::isalpha(curChar) || curChar == '_') { // id or keyword
            len = 0;
            do {
                token.value.name.push_back(static_cast<char>(curChar));
                curChar = NextChar();
                len++;
            } while ((std::isalnum(curChar) || curChar == '_') &&
                     len < MAX_ID_LEN);
            // check whether it is a keyword or not
            token.kind = GetKeywordKind(token.value.name);
        } else if (std::isdigit(curChar)) { // number
            // FIXME:
            //  checking integer overflow;
            //  no "unary plus or minus" yet;
            //  decimal only.
            long numVal = 0;
            token.kind = TK_NUM;
            do {
                numVal = numVal * 10 + (curChar - '0');
                curChar = NextChar();
            } while (std::isdigit(curChar));
            token.value.numVal = numVal;
            token.value.name = std::to_string(numVal).substr(0, MAX_ID_LEN - 1);
        } else { // '+','-','*','/',...
            token.kind = GetTokenKindOfChar(static_cast<char>(curChar));
            if (token.kind != TK_NA) {
                token.value.name = std::string(1, static_cast<char>(curChar));
                curChar = NextChar();
                // It is a line comment "//" when two '/' found.
                if (token.kind == TK_DIV && curChar == '/') {
                    // skip the comments between "//" and '\n' (or the end of file)
                    do {
                        curChar = NextChar();
                    } while (curChar != '\n' && curChar != SCC_EOF);
                    token = Token();
                    continue; // try again
                }
            } else {
                Error(__FILE__, __LINE__,
                      "Out of scc's alphabet: char '%c' or \'0x%x\'", curChar,
                      curChar);
            }
        }
        return token;
    }
}

// Init our scanner
void InitLexer(NEXT_CHAR_FUNC next) {
    if (next) {
        NextChar = next;
    }
    sccIOFileInfo.curLine = 1;
}
