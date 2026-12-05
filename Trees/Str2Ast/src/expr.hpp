#ifndef EXPR_HPP
#define EXPR_HPP
#include <array>
#include <memory>
#include "lex.hpp"

/*
  The Abstract Syntax Tree Node for an expression.

  In an abstract syntax tree, syntactic details such as parentheses in
  expressions like "(20 + 30) * 40" are considered redundant and thus ignored.

           *
         /   \
        +     40
      /   \
     20   30
 */
struct AstExprNode {
    /*
      1. The kind of an expression node:
           an operand (e.g., 300) or an operator (e.g., '+', '-', '*' and '/')

      2. To keep it simple, we use the TokenKind defined in tokens.txt.
           TK_NUM for 300, 400, ...
           TK_ADD for '+'
           TK_SUB for '-'
           TK_MUL for '*'
           TK_DIV for '/'
     */
    TokenKind op = TokenKind::TK_NA;
    /*
     The value of the token (a token is a word), consisting of two parts:

     1. an integer for representing the node's value (e.g., 300),

     2. a string for representing its name or value (e.g., "+", "t0", "t1",
     "(",
     ")", "300", ...)
     */
    Value value;

    /////////////////////////////////////////////
    // e.g.,  left and right operands of a binary operator (+, -, *, /)
    // Each node owns its kids (released automatically, RAII).
    std::array<std::unique_ptr<AstExprNode>, 2> kids;
};

using AstExprNodePtr = std::unique_ptr<AstExprNode>;

AstExprNodePtr Expression();

long EvalExpression(const AstExprNode *root);

void ReleaseAstExpr(AstExprNodePtr &root);

#endif
