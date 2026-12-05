#ifndef EXPR_HPP
#define EXPR_HPP
#include "lex.hpp"
#include <array>
#include <memory>
#include <string>
#include <vector>

constexpr int MAX_ARG_CNT = 10;
constexpr int MAX_PARAMETER_CNT = MAX_ARG_CNT;
// 8 bytes on x86_64
constexpr int CPU_WORD_SIZE_IN_BYTES = 8;
// Only support integers; NO floating point numbers in scc.
// Number of arguments passed in physical registers.
constexpr int NUM_OF_ARGS_IN_REGS = 6;

/*
    The Abstract Syntax Tree Node for an expression.
 */
struct AstExprNode {
    // The kind of an expression.
    // To keep it simple, we reuse the TokenKind defined in tokens.txt.
    TokenKind op = TK_NA;
    // The value got from lex.cpp
    //      name of id,  integer values, ...
    Value value;

    /////////////////////////////////////////////
    // e.g.,  left and right operands of an binary operator (+, -, *, /)
    std::array<AstExprNode *, 2> kids{};
    // assembly  name  for this node
    std::string accessName;
    // the offset for local/temporary variables, see The Stack Layout in func.cpp
    int offset = 0;
    // for a function call in an expression
    std::vector<AstExprNode *> args;
    // number of arguments in a function call
    int arg_cnt = 0;
    // "t1" in a function call "t1 = f()".
    std::string retValTmp;
};
using AstExprNodePtr = AstExprNode *;

/*
    All AST nodes are owned by a simple arena (a vector of unique_ptr).
    The tree itself only uses non-owning raw pointers,
    and all nodes are released automatically (RAII) when scc exits.
 */
template <typename T> T *NewAstNode() {
    static std::vector<std::unique_ptr<T>> arena;
    arena.push_back(std::make_unique<T>());
    return arena.back().get();
}

void DoExpect(const char *sccFile, int sccLine, TokenKind tk);

/*
__FILE__
    a preprocessor macro that expands to full path to the current file,
    in the form of a C string constant (e.g., "src/expr.cpp").
__LINE__
    a preprocessor macro that expands to current line number in the source file,
    as an integer (e.g., 30).
 */
#define Expect(tk) DoExpect(__FILE__, __LINE__, tk)

AstExprNodePtr Expression();

void EmitAstExprNode(AstExprNodePtr pNode);
const std::string &GetNodeNameInAssembly(AstExprNodePtr pNode);
const std::string &GetNodeNameInIR(AstExprNodePtr pNode);
int GetTmpVarNum();
int GetFrameSize();
void ResetFrameSize();
int AllocFrameOffset();
AstExprNodePtr CreateAstExprNode(TokenKind tk, const Value &val,
                                 AstExprNodePtr left, AstExprNodePtr right);
AstExprNodePtr FunctionCallExpression(const Token &savedToken);

#endif
