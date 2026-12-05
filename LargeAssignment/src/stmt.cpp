#include "stmt.hpp"
#include "decl.hpp"
#include "emit.hpp"
#include "error.hpp"
#include "func.hpp"
#include <array>
#include <cassert>
#include <string>

static bool IS_PREFIX_OF_DECL(TokenKind tk) { return tk == TK_INT; }

// #ifdef _WIN32
// #define snprintf _snprintf
// #endif

// int snprintf(char *str, size_t size, const char *format, ...);

static AstStmtNodePtr ExpressionStatement();
static AstStmtNodePtr IfStatement();
static AstStmtNodePtr WhileStatement();

static bool isPrefixOfStatement(TokenKind tk);
static int NewLabel();
/////////////////////////////////////////////////////////////////////
// The first token of a statement
static constexpr std::array<TokenKind, 9> prefixOfStmt = {
    TK_ID, TK_IF, TK_WHILE, TK_LBRACE, TK_INT, TK_INPUT, TK_OUTPUT, TK_RETURN,
    TK_DO};

///////////////////////////////////////////////////////////////////////////////
static int NewLabel() {
    static int labelNo;
    return labelNo++;
}

static AstExprNodePtr CreateLabelNode() {
    Value value;
    value.name = "Label_" + std::to_string(NewLabel());
    return CreateAstExprNode(TK_LABEL, value, nullptr, nullptr);
}

static AstStmtNodePtr CreateStmtNode(TokenKind op) {
    // value-initialized node, owned by the AST arena (see expr.hpp)
    AstStmtNodePtr pNode = NewAstNode<AstStmtNode>();
    pNode->op = op;
    return pNode;
}

// Test whether the token tk can be the first token of a statement in scc.
static bool isPrefixOfStatement(TokenKind tk) {
    for (TokenKind prefix : prefixOfStmt) {
        if (tk == prefix) {
            return true;
        }
    }
    return false;
}

/*
  GlobalDeclStatement:
      Declaration ;
 */
static AstStmtNodePtr GlobalDeclStatement() {
    if (IS_PREFIX_OF_DECL(curToken.kind)) {
        // declaration ;
        AstStmtNodePtr decl = CreateStmtNode(TK_GLOBAL_DECL_STMT);
        decl->expr = Declaration();
        Expect(TK_SEMICOLON);
        return decl;
    } else {
        Error(__FILE__, __LINE__, "'long' expected");
        return nullptr;
    }
}

/*
    GlobalDeclStatements:
        GlobalDeclStatement  GlobalDeclStatement  ...  GlobalDeclStatement
 */
AstStmtNodePtr GlobalDeclStatements() {
    AstStmtNodePtr decls;
    AstStmtNodePtr *pStmt;

    decls = CreateStmtNode(TK_GLOBAL_DECL_STMTS);
    pStmt = &(decls->next);
    while (IS_PREFIX_OF_DECL(curToken.kind)) {
        *pStmt = GlobalDeclStatement();
        pStmt = &((*pStmt)->next);
    }
    return decls;
}

// Save the local declaration in current function definition (i.e., GetCurFuncDef())
static void HandleOneLocalDecl(AstExprNodePtr pNode) {
    if (pNode && pNode->op == TK_ID) {
        /**********************************************************
            FIXME:
                need to check whether there are redefinitions of local variables
         **********************************************************/
        AstFuncDefNodePtr func = GetCurFuncDef();
        int cnt = func->local_vars_cnt;
        func->local_vars.emplace_back();
        func->local_vars[cnt].op = TK_ID;
        func->local_vars[cnt].value = pNode->value; // curToken.value;
        // minus offset for local variables
        func->local_vars[cnt].offset = AllocFrameOffset();
        func->local_vars_cnt++;
    }
}

/*
    ExpressionStatement:
          ID = Expression;
          ID (Expression, Expression, ..., Expression);
          Declaration;
  */
static AstStmtNodePtr ExpressionStatement() {
    if (curToken.kind == TK_ID) {
        AstStmtNodePtr res_stmt = nullptr;
        Token savedToken = curToken;
        NEXT_TOKEN();
        if (curToken.kind == TK_ASSIGN) {
            //	id = expression;
            AstStmtNodePtr assign = CreateStmtNode(TK_ASSIGN);
            assign->kids[0] =
                CreateAstExprNode(TK_ID, savedToken.value, nullptr, nullptr);
            NEXT_TOKEN();
            assign->expr = Expression();
            res_stmt = assign;
        } else if (curToken.kind == TK_LPAREN) {
            // FUNCTION CALL
            // id (expr, expr, ...)
            AstStmtNodePtr call = CreateStmtNode(TK_CALL);
            call->expr = FunctionCallExpression(savedToken);
            res_stmt = call;
        } else {
            Error(__FILE__, __LINE__, "'=' expected");
        }
        Expect(TK_SEMICOLON);
        return res_stmt;
    }
#if 1                                            // 	allow local variables.
    else if (IS_PREFIX_OF_DECL(curToken.kind)) { // long var;
        // declaration ;
        AstStmtNodePtr decl = CreateStmtNode(TK_LOCAL_DECL_STMT);
        decl->expr = Declaration();
        Expect(TK_SEMICOLON);
        HandleOneLocalDecl(decl->expr);
        return decl;
    }
#endif
    else {
        Error(__FILE__, __LINE__, "'id' or 'long' expected");
        return nullptr;
    }
}

/**************************************************
    IfStatement:
       if (Expression) Statement
       if (Expression) Statement else Statement
   
    Semantics:
    
       (1)  if(Expression) Statement_1 else Statement_2
   
               if(!Expression) 
                   goto label_false
   
               Statement_1
               goto label_next
   
       label_false:  //  this label is saved in IfStatement.kids[0]
               Statement_2
   
       label_next:   //  this label is saved in IfStatement.kids[1]
               ...
   
       (2)  if(Expression) Statement
       
               if(!Expression)	
                   goto label_next
               Statement
       label_next:   // this label is saved in IfStatement.kids[0]
               ...
 **************************************************/
static AstStmtNodePtr IfStatement() {
    AstStmtNodePtr ifStmt = nullptr;

    ifStmt = CreateStmtNode(TK_IF);
    Expect(TK_IF);
    Expect(TK_LPAREN);
    ifStmt->expr = Expression();
    Expect(TK_RPAREN);

    ifStmt->thenStmt = Statement();
    ifStmt->kids[0] = CreateLabelNode();
    if (curToken.kind == TK_ELSE) {
        NEXT_TOKEN();
        ifStmt->elseStmt = Statement();
        // label for the statement after if-statement
        ifStmt->kids[1] = CreateLabelNode();
    }

    return ifStmt;
}

/**********************************************
    WhileStatement:
        while (Expression) Statement
  
    Semantics:
  
          label_begin:         // saved in WhileStatement.kids[0]
  
                if(!Expression)  
                    goto	label_next
                
                Statement
                
                goto label_begin
  
          label_next:         //  saved in WhileStatement.kids[1]
                ...
 **********************************************/
static AstStmtNodePtr WhileStatement() {
    AstStmtNodePtr whileStmt = nullptr;
    whileStmt = CreateStmtNode(TK_WHILE);

    whileStmt->kids[0] = CreateLabelNode();
    Expect(TK_WHILE);
    Expect(TK_LPAREN);
    whileStmt->expr = Expression();
    Expect(TK_RPAREN);
    whileStmt->thenStmt = Statement();
    // label for the statement after while
    whileStmt->kids[1] = CreateLabelNode();
    return whileStmt;
}

/**********************************************
    DoWhileStatement:
          do Statement while (Expression);
 
    Semantics:   
         label_begin:     // saved in DoWhileStatement.kids[0]
 
             Statement
 
             if(Expression)
                 goto label_begin
 
         label_next:     //  saved in DoWhileStatement.kids[1]
             ....
 **********************************************/
static AstStmtNodePtr DoWhileStatement() {
    AstStmtNodePtr doWhileStmt = nullptr;

    /*
      Create a sub-tree for the do-while statement.
      It is similar with the code in WhileStatement().
  
      Q11. call CreateStmtNode(TK_DO) to create an AST node and save the return value in doWhileStmt
      Q12. call Expect() to match TK_DO in the input file
      Q13. call CreateLabelNode() to create an AST node for label_begin, and save the return value in doWhileStmt->kids[0]
      Q14. call Statement() to create an AST node for the Statement, and save the return value in doWhileStmt->thenStmt
      Q15. call Expect() to match TK_WHILE in the input file
      Q16. call Expect() to match TK_LPAREN in the input file
      Q17. call Expression() to create an AST node for the Expression in do-while, and save the return value in doWhileStmt->expr.
      Q18. call Expect() to match TK_RPAREN in the input file
      Q19. call Expect() to match TK_SEMICOLON in the input file
      Q20. call CreateLabelNode() to create an AST node for label_next, and save the return value in doWhileStmt->kids[1]     
     */
    ////////////////////////////////////////////////////////////////////////////////////
    //
    //    Please read the above comments first and then complete the following code (Q11-Q20).
    //
    ////////////////////////////////////////////////////////////////////////////////////

    // Q11. ___________________
    // Q12. ___________________
    // Q13. ___________________
    // Q14. ___________________
    // Q15. ___________________
    // Q16. ___________________
    // Q17. ___________________
    // Q18. ___________________
    // Q19. ___________________
    // Q20. ___________________

    return doWhileStmt;
}

/*
    CompoundStatement:
        {Statement  Statement   ...  Statement}
  
    Semantics:
        The list of statements is saved in CompoundStatement.next.
 */
AstStmtNodePtr CompoundStatement() {
    AstStmtNodePtr comStmt;
    AstStmtNodePtr *pStmt;
    //Value value;

    comStmt = CreateStmtNode(TK_COMPOUND);
    pStmt = &(comStmt->next);

    Expect(TK_LBRACE);
    while (isPrefixOfStatement(curToken.kind)) {
        *pStmt = Statement();
        pStmt = &((*pStmt)->next);
    }
    Expect(TK_RBRACE);
    return comStmt;
}

/*
    IOStatement:

        output(ID);
        input(ID);
  */
static AstStmtNodePtr IOStatement(TokenKind tk) {
    AstStmtNodePtr ioStmt;
    ioStmt = CreateStmtNode(tk);
    Expect(tk);
    Expect(TK_LPAREN);
    if (curToken.kind == TK_ID) {
        ioStmt->expr =
            CreateAstExprNode(curToken.kind, curToken.value, nullptr, nullptr);
        NEXT_TOKEN();
    } else {
        Error(__FILE__, __LINE__, "'id' expected");
    }
    Expect(TK_RPAREN);
    Expect(TK_SEMICOLON);
    return ioStmt;
}

/* 
    ReturnStatement:
        return Expresion;
 */
static AstStmtNodePtr ReturnStatement() {
    AstStmtNodePtr returnStmt = nullptr;
    returnStmt = CreateStmtNode(TK_RETURN);
    Expect(TK_RETURN);
    returnStmt->expr = Expression();
    // FIXME: allocate a temporary for the return value
    // returnStmt->expr->offset = AllocFrameOffset();
    Expect(TK_SEMICOLON);
    return returnStmt;
}

/*
    Statement:
          IfStatement
          WhileStatement
          DoWhileStatement
          CompoundStatement
          ExpressionStatement
          IOStatement
          ReturnStatement
 */
AstStmtNodePtr Statement() {
    switch (curToken.kind) {
    case TK_IF:
        return IfStatement();
    case TK_WHILE:
        return WhileStatement();
    case TK_DO:
        return DoWhileStatement();
    case TK_LBRACE:
        return CompoundStatement();
    case TK_ID:
    case TK_INT:
        return ExpressionStatement();
    case TK_INPUT:
    case TK_OUTPUT:
        return IOStatement(curToken.kind);
    case TK_RETURN:
        return ReturnStatement();
    default:
        break;        
    }

    assert(0);
    return nullptr;
}

/*
    Generate assembly code for a statement
 */
void EmitStatementNode(AstStmtNodePtr stmt) {
    if (!stmt) {
        return;
    }
    switch (stmt->op) {
    case TK_IF:
        /*****************************************************
                 Refer to comments for IfStatement()
         ******************************************************/
        if (stmt->kids[0] && stmt->kids[1]) {

            EmitAstExprNode(stmt->expr);
            EmitComments("\n");
            EmitIR("# start of if(%s) {} else {}", GetNodeNameInIR(stmt->expr).c_str());
            EmitIR("# if(!%s) goto %s", GetNodeNameInIR(stmt->expr).c_str(),
                   stmt->kids[0]->value.name.c_str());
            EmitAssembly("cmpq $0, %s", GetNodeNameInAssembly(stmt->expr).c_str());
            EmitAssembly("je %s", stmt->kids[0]->value.name.c_str());
            EmitStatementNode(stmt->thenStmt);
            EmitIR("# goto %s", stmt->kids[1]->value.name.c_str());
            EmitAssembly("jmp %s", stmt->kids[1]->value.name.c_str());
            EmitComments("\n");
            EmitIR("# else");
            EmitLabel("%s:", stmt->kids[0]->value.name.c_str());
            EmitStatementNode(stmt->elseStmt);
            EmitIR("# end of if(%s) {} else {}", GetNodeNameInIR(stmt->expr).c_str());
            EmitLabel("%s:", stmt->kids[1]->value.name.c_str());
        } else {
            EmitComments("\n");
            EmitIR("# start of if(%s) {}", GetNodeNameInIR(stmt->expr).c_str());
            EmitIR("# if(!%s) goto %s", GetNodeNameInIR(stmt->expr).c_str(),
                   stmt->kids[0]->value.name.c_str());
            EmitAstExprNode(stmt->expr);
            EmitAssembly("cmpq $0, %s", GetNodeNameInAssembly(stmt->expr).c_str());
            EmitAssembly("je %s", stmt->kids[0]->value.name.c_str());
            EmitStatementNode(stmt->thenStmt);
            EmitIR("# end of if(%s) {}", GetNodeNameInIR(stmt->expr).c_str());
            EmitLabel("%s:", stmt->kids[0]->value.name.c_str());
        }
        break;
    case TK_DO:
        /*****************************************************
                Refer to comments for DoWhileStatement()
         *****************************************************/
        EmitComments("\n");
        EmitIR("# start of do {} while (%s);", GetNodeNameInIR(stmt->expr).c_str());
        EmitLabel("%s:", stmt->kids[0]->value.name.c_str());
        EmitStatementNode(stmt->thenStmt);
        EmitAstExprNode(stmt->expr);
        EmitComments("\n");
        EmitIR("# if(%s) goto %s", GetNodeNameInIR(stmt->expr).c_str(),
               stmt->kids[0]->value.name.c_str());
        EmitAssembly("cmpq $0, %s", GetNodeNameInAssembly(stmt->expr).c_str());
        EmitAssembly("jne %s", stmt->kids[0]->value.name.c_str());
        EmitComments("\n");
        EmitIR("# end of do {} while(%s)", GetNodeNameInIR(stmt->expr).c_str());
        EmitLabel("%s:", stmt->kids[1]->value.name.c_str());
        break;
    case TK_WHILE:
        /*****************************************************
            Refer to comments for WhileStatement()
         ******************************************************/
        EmitComments("\n");
        EmitIR("# start of while (%s) {}", GetNodeNameInIR(stmt->expr).c_str());
        EmitLabel("%s:", stmt->kids[0]->value.name.c_str());
        EmitAstExprNode(stmt->expr);
        EmitIR("# if(!%s) goto %s", GetNodeNameInIR(stmt->expr).c_str(),
               stmt->kids[1]->value.name.c_str());
        EmitAssembly("cmpq $0, %s", GetNodeNameInAssembly(stmt->expr).c_str());
        EmitAssembly("je %s", stmt->kids[1]->value.name.c_str());
        EmitComments("\n");
        EmitStatementNode(stmt->thenStmt);
        EmitComments("\n");
        EmitIR("# goto %s", stmt->kids[0]->value.name.c_str());
        EmitAssembly("jmp %s", stmt->kids[0]->value.name.c_str());
        EmitComments("\n");
        EmitIR("# end of while(%s) do {}", GetNodeNameInIR(stmt->expr).c_str());
        EmitLabel("%s:", stmt->kids[1]->value.name.c_str());

        break;
    case TK_COMPOUND:
        /*****************************************************
            {Statement Statement ... Statement}
         ******************************************************/
        while (stmt->next) {
            EmitStatementNode(stmt->next);
            stmt = stmt->next;
        }
        break;
    case TK_GLOBAL_DECL_STMTS: // global variables
        while (stmt->next) {
            EmitGlobalDeclarationNode(stmt->next->expr);
            stmt = stmt->next;
        }
        break;
    case TK_ASSIGN: // id = expression;
        EmitAstExprNode(stmt->expr);
        if (stmt->kids[0] && stmt->expr) {
            EmitIR("# %s = %s;", GetNodeNameInIR(stmt->kids[0]).c_str(),
                   GetNodeNameInIR(stmt->expr).c_str());
            EmitAssembly("movq %s, %%rax", GetNodeNameInAssembly(stmt->expr).c_str());
            EmitAssembly("movq %%rax, %s",
                         GetNodeNameInAssembly(stmt->kids[0]).c_str());
        }
        break;
    case TK_INPUT: // input(id);
        // printf("\tinput(%s) \n",stmt->expr->value.name.c_str());
        /****************************************************
          Example:
     
            leaq .input_fmtstr, %rdi
            leaq a, %rsi
            movq $0, %rax
            call scanf
         *****************************************************/
        EmitIR("# input(%s);", GetNodeNameInIR(stmt->expr).c_str());
        EmitAssembly("leaq %s, %%rdi", INPUT_FORMAT_STR_NAME);
        EmitAssembly("leaq %s, %%rsi", GetNodeNameInAssembly(stmt->expr).c_str());
        EmitAssembly("movq $0, %%rax");
        EmitAssembly("call scanf");
        break;
    case TK_OUTPUT: // output(id);
        // printf("\toutput(%s) \n",stmt->expr->value.name.c_str());
        /*****************************************************
         Example:

            leaq .output_fmtstr, %rdi
            movq a, %rsi
            movq $0, %rax      // No floating point numbers in SCC
            call printf
         *****************************************************/
        EmitIR("# output(%s);", GetNodeNameInIR(stmt->expr).c_str());
        EmitAssembly("leaq %s, %%rdi", OUTPUT_FORMAT_STR_NAME);
        EmitAssembly("movq %s, %%rsi", GetNodeNameInAssembly(stmt->expr).c_str());
        EmitAssembly("movq $0, %%rax");
        EmitAssembly("call printf");
        break;
    case TK_CALL: // function call:  f(expr, expr, ...);
        /*****************************************************
         Refer to 
              FunctionCallExpression() in expr.cpp
              ExpressionStatement() in stmt.cpp
        *****************************************************/
        EmitAstExprNode(stmt->expr);
        break;
    case TK_RETURN: // return expression;
        EmitAstExprNode(stmt->expr);
        EmitIR("# return %s;", GetNodeNameInIR(stmt->expr).c_str());
        EmitComments(
            "# Save current function's return value %s in register rax",
            GetNodeNameInIR(stmt->expr).c_str());
        EmitAssembly("movq %s, %%rax", GetNodeNameInAssembly(stmt->expr).c_str());
        break;
    default:
        break;
    }
}


