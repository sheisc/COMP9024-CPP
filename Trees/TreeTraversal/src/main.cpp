#include <cstdio>
#include <cstdlib>
#include "BiTree.hpp"


void PrintNodeInfo(BiTreeNodePtr pNode) {
    printf("Visiting %s\n", pNode->value.name.c_str());
    pNode->visited = true;
}

int main() {

    // Create a binary tree
    BiTreeNodePtr root = CreateBinaryTree();

    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    //system("rm -f images/*.dot images/*.png");
      
    //GenOneImage(root, "OurBiTree", "images/OurBiTree", 0);
    
    printf("*****************  PreOrderTraversal() **********************\n");
    PreOrderTraversal(root, PrintNodeInfo);
    printf("\n\n");

    printf("*****************  InOrderTraversal() **********************\n");
    InOrderTraversal(root, PrintNodeInfo);
    printf("\n\n");


    printf("*****************  PostOrderTraversal() **********************\n");
    PostOrderTraversal(root, PrintNodeInfo);
    printf("\n\n");

    printf("*****************  PreOrderTraversal2() **********************\n");
    ResetNodeState(root);
    PreOrderTraversal2(root, PrintNodeInfo);
    printf("\n\n");

    printf("*****************  PostOrderTraversal2() **********************\n");
    ResetNodeState(root);
    PostOrderTraversal2(root, PrintNodeInfo);
    printf("\n\n");

    printf("*****************  NonRecursiveTraversal(Preorder) **********************\n");
    NonRecursiveTraversal(root, PrintNodeInfo, NodeState::NS_FROM_UP);
    printf("\n\n");

    printf("*****************  NonRecursiveTraversal(Inorder) **********************\n");
    NonRecursiveTraversal(root, PrintNodeInfo, NodeState::NS_FROM_LEFT);
    printf("\n\n");


    printf("*****************  NonRecursiveTraversal(Postorder) **********************\n");
    NonRecursiveTraversal(root, PrintNodeInfo, NodeState::NS_FROM_RIGHT);
    printf("\n\n");    

    // Free the heap memory
    ReleaseBinaryTree(root);

    return 0;
}
