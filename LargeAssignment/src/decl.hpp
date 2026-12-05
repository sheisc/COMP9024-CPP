#ifndef DECL_HPP
#define DECL_HPP
#include "expr.hpp"
#include "lex.hpp"
AstExprNodePtr Declaration();
void EmitGlobalDeclarationNode(AstExprNodePtr pNode);
#endif
