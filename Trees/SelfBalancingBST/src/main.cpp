#include <cstdio>
#include <cstdlib>
#include <vector>
#include "BiTree.hpp"

void PrintNodeInfo(BiTreeNodePtr pNode) {
    printf("%s ", pNode->value.name.c_str());
    // For debugging
    fflush(stdout);
    //pNode->visited = true;
}

void TestAVLTree(const std::vector<long> &nums, long &cnt) {
    // Create an empty binary tree
    BiTreeNodePtr root = nullptr;    
    int n = static_cast<int>(nums.size());

    printf("*******************************  Testing BiTreeInsert() *******************************\n\n\n");
    for (int i = 0; i < n; i++) {
        BiTreeInsert(root, root, nums[i], nullptr, cnt);

        printf("After inserting %ld \n", nums[i]);

        printf("----------------  InOrderTraversal() ----------------\n");
        InOrderTraversal(root, PrintNodeInfo);
        printf("\n-----------------------------------------------------\n\n");

        cnt++;              
        GenOneImage(root, "BiTreeBiTreeInsert", "images/BiTreeBiTreeInsert", cnt);        
    } 

    printf("\n\n\n*******************************  Testing BiTreeDelete() *******************************\n\n\n");

    GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
    for (int i = 0; i < n; i++) {                        
        BiTreeDelete(root, root, nums[i], cnt);
        printf("After deleting %ld \n", nums[i]);
        printf("----------------  InOrderTraversal() ----------------\n");
        InOrderTraversal(root, PrintNodeInfo);
        printf("\n-----------------------------------------------------\n\n");

        cnt++;              
        GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);        
    }
    printf("\n");

    // Free the heap memory
    ReleaseBinaryTree(root);       
}

int main() {
    long cnt = 0;

    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");

    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");
  
    
    std::vector<long> nums = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    //std::vector<long> nums = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    TestAVLTree(nums, cnt);

    std::vector<long> LLnums = {30, 20, 10};
    TestAVLTree(LLnums, cnt);    

    std::vector<long> RRnums = {10, 20, 30};
    TestAVLTree(RRnums, cnt);

    std::vector<long> LRnums = {30, 10, 20};
    TestAVLTree(LRnums, cnt);

    std::vector<long> RLnums = {10, 30, 20};
    TestAVLTree(RLnums, cnt);

    std::vector<long> nums201030 = {20, 10, 30};
    TestAVLTree(nums201030, cnt);

    std::vector<long> nums203010 = {20, 30, 10};
    TestAVLTree(nums203010, cnt);    
    return 0;
}
