#ifndef STMT_HPP
#define STMT_HPP
#include "expr.hpp"
#include "lex.hpp"
#include <array>

/*
    AST node for different statements.
    We use the field op to distinguish different statements.
 */
struct AstStmtNode {
    // The kind of a statement.
    // To keep it simple, we reuse the TokenKind defined in tokens.txt.
    TokenKind op = TK_NA;
    // The value got from lex.cpp
    //      name of id,  integer values, ...
    Value value;
    /////////////////////////////
    /*
    1. Used in IfStatement and WhileStatement for labels
        See the comments for IfStatement() in stmt.cpp.
    2. Other statements might use these fields for other purposes.
        see ExpressionStatement()
    */
    std::array<AstExprNode *, 2> kids{};
    /*
    1. See IfStatement() in stmt.cpp
          if (expr)
            thenStmt
          else
            elseStmt

          nextStmt
     2. Other statements might reuse part of these fields.
        For example, WhileStatement only use expr, thenStmt, and next.
    */
    AstExprNode *expr = nullptr;
    AstStmtNode *thenStmt = nullptr;
    AstStmtNode *elseStmt = nullptr;
    AstStmtNode *next = nullptr;
};

using AstStmtNodePtr = AstStmtNode *;

AstStmtNodePtr CompoundStatement();
AstStmtNodePtr GlobalDeclStatements();
AstStmtNodePtr Statement();
void EmitStatementNode(AstStmtNodePtr stmt);
#endif
