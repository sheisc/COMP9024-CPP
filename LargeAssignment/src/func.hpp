#ifndef FUNC_HPP
#define FUNC_HPP
#include "stmt.hpp"
#include <vector>

constexpr int MAX_PARAMETERS_CNT = 10;
constexpr int MAX_LOCAL_VARS_CNT = 64;

/*
    Abstract syntax tree node for a function definition.
 */
struct AstFuncDefNode {
    // TK_FUNC
    TokenKind op = TK_FUNC;
    // Function's name
    Value value;

    ///////////////////////////////////////////////
    // The local symbol table of the function:
    //
    //     paras and local_vars
    //
    ///////////////////////////////////////////////

    // for function parameters
    std::vector<AstExprNode> paras;
    // number of parameters defined
    int para_cnt = 0;
    // for local variables
    std::vector<AstExprNode> local_vars;
    // number of local variables defined in the function body
    int local_vars_cnt = 0;

    // number of temporary variables
    int tmpVarNum = 0;
    // the frame size (including stack space needed for local and temporary variables)
    int frameSize = 0;

    // funcBody
    AstStmtNodePtr funcBody = nullptr;
    // next function
    AstFuncDefNode *next = nullptr;
};

using AstFuncDefNodePtr = AstFuncDefNode *;

AstFuncDefNodePtr FunctionDefinitions();
void EmitFuncDefNode(AstFuncDefNodePtr func);

AstFuncDefNodePtr GetCurFuncDef();
void SetCurFuncDef(AstFuncDefNodePtr func);

#endif
