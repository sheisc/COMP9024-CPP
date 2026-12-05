#include <cstdio>
#include <cstdlib>
#include "BiTree.hpp"

void PrintNodeInfo(BiTreeNodePtr pNode) {
    std::printf("%s ", pNode->value.name.c_str());
    // For debugging
    std::fflush(stdout);
    pNode->visited = true;
}

int main() {
    static long cnt = 0;

    // Create an empty binary tree
    BiTreeNodePtr root = nullptr;

        // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    /*
     'nums[]' contains the pre-order traversal of the following binary search tree.

                       50
                    /      \
                  20        70
                 /  \      /  \
                10  30    60  100
                      \        /
                      40      90
                             /
                            80
     */
    std::printf("*******************************  Testing BiTreeInsert() *******************************\n\n\n");
    long nums[] = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    for (long num : nums) {
        BiTreeInsert(root, num, nullptr);

        std::printf("After inserting %ld \n", num);

        std::printf("*****************  InOrderTraversal() **********************\n");
        InOrderTraversal(root, PrintNodeInfo);
        std::printf("\n\n");

        cnt++;
        GenOneImage(root, "BiTreeBiTreeInsert", "images/BiTreeBiTreeInsert", cnt);
    }
    std::printf("\n");


    std::printf("\n\n\n*******************************  Testing BiTreeSearch() *******************************\n\n\n");
    long targetVal = 80;

    BiTreeNodePtr node = nullptr;
    std::printf("After completing the code in Q1-Q5 (BiTree.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);
    //node = BiTreeSearch(root, targetVal);
    if (node) {
        std::printf("Found: BiTreeSearch(root, %ld) == %ld\n\n", node->value.numVal, targetVal);
    } else {
        std::printf("Not Found: BiTreeSearch(root, %ld) == NULL\n\n", targetVal);
    }

    //
    node = BiTreeMinValueNode(root);

    if (node) {
        std::printf("BiTreeMinValueNode(root) == %ld\n\n", node->value.numVal);
    }

    std::printf("\n\n\n*******************************  Testing BiTreeDelete() *******************************\n\n\n");
    cnt = 0;
    GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
    for (long num : nums) {
        BiTreeDelete(root, root, num);
        std::printf("After deleting %ld \n", num);
        std::printf("*****************  InOrderTraversal() **********************\n");
        InOrderTraversal(root, PrintNodeInfo);
        std::printf("\n\n");

        //cnt++;
        //GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
    }
    std::printf("\n");

    // Free the heap memory
    ReleaseBinaryTree(root);

    return 0;
}
