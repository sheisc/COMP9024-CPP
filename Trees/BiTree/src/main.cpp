#include <cstdio>
#include "expr.hpp"


int main() {
    
    // Create a binary tree
    AstExprNodePtr expr = Expression();
    
    // Perform a postorder traversal of the binary tree
    long result = EvalExpression(expr.get());  
    
    // Output the result
    printf("\n9000 + (6 * 4) == %ld\n", result);
    
    // Free the heap memory
    ReleaseAstExpr(expr);
    
    return 0;
}
