#include <cstdio>
#include <cstdlib>      // system()
#include <ctime>        // time()
#include <cassert>
#include <cmath>        // log2()
#include <random>       // std::mt19937
#include <utility>      // std::swap()
#include <vector>
#include "RedBlackTree.hpp"
#include "BTree.hpp"
#include "BTree2Dot.hpp"
#include "RBTree2Dot.hpp"

static constexpr long MAX_NUM_OF_RANDOM_KEYS = 1024 * 1024 * 16;

// random number generator (srandom()/random() in C)
static std::mt19937 rng;

void PrintNodeInfo(RBTreeNodePtr pNode) {
    printf("%ld ", pNode->value.numVal);
    // For debugging
    fflush(stdout);
    //pNode->visited = true;
}

/*
    Randomly generate n integers in {0, 1, 2, ..., n-1} and store them in indexes one by one.
 */
void GenRandomIndexes(std::vector<long> &indexes, long n, bool shuffle) {
    assert(n > 0);
    indexes.resize(n);
    // Generate a sorted list {0, 1, 2, ..., n-1}
    for (long i = 0; i < n; i++) {
        indexes[i] = i;
    }
    if (shuffle) {
        long x;
        long count = n;
        // randomly generate an integer x in {0, 1, 2, 3, count-1},
        while (count > 0) {
            x = static_cast<long>(rng());
            x %= count;
            std::swap(indexes[x], indexes[count - 1]);
            count--;
        }
    }
}

static void TestRBTree(const std::vector<long> &nums, long &cnt, bool checkRBTree, bool hasOutput) {
    // Create an empty binary tree
    RBTreeNodePtr root = CreateRBTree();
    long errCnt = 0;
    long btreeCnt = 0;
    long n = static_cast<long>(nums.size());

    SetIntermediateImages(hasOutput);

    // printf("*******************************  Testing RBTreeInsert() *******************************\n\n\n");
    for (long i = 0; i < n; i++) {
        if (hasOutput) {
            cnt++;              
            RBTreeGenOneImage(root, "RBTree", "images/RBTree1Insert", cnt, "Before RBTreeInsert()", nums[i]);
        }
        RBTreeInsert(root, root, nums[i], nullptr, cnt);
        if (checkRBTree) {
            if (!IsRBTree(root)) {
                errCnt++;
            }
        }

        if (hasOutput) {
            InOrderTraversal(root, PrintNodeInfo);
            printf("\n"); 
            cnt++;              
            RBTreeGenOneImage(root, "RBTree", "images/RBTree1Insert", cnt, "After RBTreeInsert()", nums[i]); 
            // convert the red-black tree to a 2-3-4 tree.
            BTreeNode *pNode = RBTreeTo234Tree(root);
            btreeCnt++;
            BTreeGenOneImage(pNode, "RBTree", "images/RBTree3BTree", btreeCnt);
            ReleaseBTree(pNode);                       
        }
    }

    printf("| $2^{%ld}$ | %ld | %ld |\n", static_cast<long>(std::log2(static_cast<double>(n))), RBTreeBlackHeight(root), RBTreeGetRealHeight(root));

    assert(errCnt == 0);

    // printf("*******************************  Testing RBTreeDelete() *******************************\n\n\n");
    for (long i = 0; i < n; i++) {
        if (hasOutput) {
            cnt++;              
            RBTreeGenOneImage(root, "RBTree", "images/RBTree2Delete", cnt, "Before RBTreeDelete()", nums[i]);           
        }
        RBTreeDelete(root, root, nums[i], cnt);
        if (checkRBTree) {        
            if (!IsRBTree(root)) {
                errCnt++;
            }
        }
        if (hasOutput) {
            InOrderTraversal(root, PrintNodeInfo);
            printf("\n");   
            cnt++;              
            RBTreeGenOneImage(root, "RBTree", "images/RBTree2Delete", cnt, "After RBTreeDelete()", nums[i]);
        }
        //BTreeNode *pNode = RBTreeTo234Tree(root);       
    }

    assert(errCnt == 0);
    // Free the heap memory
    ReleaseRBTree(root);       
}

int main() {
    long cnt = 0;
    rng.seed(static_cast<unsigned>(time(nullptr)));

    system("mkdir -p diagrams");
    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");
     
    std::vector<long> nums = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    TestRBTree(nums, cnt, true, true);

    // random inputs 
    long n = 16;
    while (n <= MAX_NUM_OF_RANDOM_KEYS) {
        std::vector<long> indexes;
        GenRandomIndexes(indexes, n, true);
        TestRBTree(indexes, cnt, false, false);
        n *= 4;
    }
    return 0;
}
