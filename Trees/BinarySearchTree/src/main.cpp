#include <cstdio>
#include <cstdlib>
#include "BiTree.hpp"

void PrintNodeInfo(BiTreeNode *pNode) {
    printf("%s ", pNode->value.name.c_str());
    // For debugging
    fflush(stdout);
    pNode->visited = true;
}

int main() {
    static long cnt = 0;

    // Create an empty binary tree
    BiTreeNodePtr root = nullptr;

        // create a sub-directory 'images' (if it is not present) in the current directory
    [[maybe_unused]] int ret = system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    ret = system("rm -f images/*.dot images/*.png");     
 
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
    printf("*******************************  Testing BiTreeInsert() *******************************\n\n\n");
    long nums[] = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    for (long num : nums) {
        BiTreeInsert(root, num, nullptr);

        //root = BiTreeInsert2(std::move(root), num, nullptr);

        printf("After inserting %ld \n", num);

        printf("*****************  InOrderTraversal() **********************\n");
        InOrderTraversal(root.get(), PrintNodeInfo);
        printf("\n\n");

        cnt++;              
        GenOneImage(root.get(), "BiTreeBiTreeInsert", "images/BiTreeBiTreeInsert", cnt);        
    }
    printf("\n");

    BiTreeNode *node = nullptr;
#if 0
    printf("\n\n\n*******************************  Testing BiTreeSearch() *******************************\n\n\n");
    long targetVal = 80;
        
    printf("After completing the code in Q1-Q5 (BiTree.cpp), please also uncomment line %d in %s:\n\n", (__LINE__ + 1), __FILE__);    
    //node = BiTreeSearch(root.get(), targetVal);
    if (node) {
        printf("Found: BiTreeSearch(root, %ld) == %ld\n\n", node->value.numVal, targetVal);
    } else {
        printf("Not Found: BiTreeSearch(root, %ld) == NULL\n\n", targetVal);
    }
#endif

    //
    node = BiTreeMinValueNode(root.get());

    if (node) {
        printf("BiTreeMinValueNode(root) == %ld\n\n", node->value.numVal);
    }

    printf("\n\n\n*******************************  Testing BiTreeDelete() *******************************\n\n\n");
    cnt = 0;
    GenOneImage(root.get(), "BiTreeDelete", "images/BiTreeDelete", cnt);
    for (long num : nums) {                        
        BiTreeDelete(root, root, num);

        //root = BiTreeDelete2(std::move(root), num);
        
        printf("After deleting %ld \n", num);
        printf("*****************  InOrderTraversal() **********************\n");
        InOrderTraversal(root.get(), PrintNodeInfo);
        printf("\n\n");

        //cnt++;              
        //GenOneImage(root.get(), "BiTreeDelete", "images/BiTreeDelete", cnt);        
    }
    printf("\n");      

    // Free the heap memory
    ReleaseBinaryTree(root);

    return 0;
}
