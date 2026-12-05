#include <cstdio>
#include <cstdlib>
#include "BiTree.hpp"


void PrintNodeInfo(BiTreeNodePtr pNode) {
    std::printf("Visiting %s\n", pNode->value.name.c_str());
    pNode->visited = true;
}

int main() {

    // Create a binary tree
    BiTreeNodePtr root = CreateBinaryTree();

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    //std::system("rm -f images/*.dot images/*.png");

    //GenOneImage(root, "OurBiTree", "images/OurBiTree", 0);

    std::printf("*****************  PreOrderTraversal() **********************\n");
    PreOrderTraversal(root, PrintNodeInfo);
    std::printf("\n\n");

    std::printf("*****************  InOrderTraversal() **********************\n");
    InOrderTraversal(root, PrintNodeInfo);
    std::printf("\n\n");


    std::printf("*****************  PostOrderTraversal() **********************\n");
    PostOrderTraversal(root, PrintNodeInfo);
    std::printf("\n\n");

    std::printf("*****************  PreOrderTraversal2() **********************\n");
    ResetNodeState(root);
    PreOrderTraversal2(root, PrintNodeInfo);
    std::printf("\n\n");

    std::printf("*****************  InOrderTraversal2() **********************\n");
    ResetNodeState(root);
    std::printf("After completing the code in Q1-Q5 (BiTree.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //InOrderTraversal2(root, PrintNodeInfo);
    std::printf("\n\n");

    std::printf("*****************  PostOrderTraversal2() **********************\n");
    ResetNodeState(root);
    PostOrderTraversal2(root, PrintNodeInfo);
    std::printf("\n\n");

    // Free the heap memory
    ReleaseBinaryTree(root);

    return 0;
}
