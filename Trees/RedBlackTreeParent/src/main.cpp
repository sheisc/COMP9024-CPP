#include <cstdio>
#include <cstdlib>      // system()
#include <ctime>        // time()
#include <cassert>
#include <random>       // std::mt19937
#include <utility>      // std::swap()
#include <vector>
#include "RedBlackTree.hpp"
#include "RBTree2Dot.hpp"

// random number generator (srandom()/random() in C)
static std::mt19937 rng;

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

static long imgCount = 0;

static void TestRBTree(const std::vector<long> &nums, bool checkRBTree, bool hasOutput) {
    RBTree *pRBTree = CreateRBTree();
    long n = static_cast<long>(nums.size());
    
    for (long i = 0; i < n; i++) {
        RBTreeInsert(pRBTree, nums[i]);
        if (checkRBTree) {
            assert(IsRBTree(pRBTree));
        }
        if (hasOutput) {            
            RBTreePrintInOrder(pRBTree);
            RBTreeGenOneImage(pRBTree, "RBTree", "images/RBTree", imgCount);
            imgCount++;
        }
    }
    for (long i = 0; i < n; i++) {
        RBTreeDelete(pRBTree, nums[i]);
        if (checkRBTree) {
            assert(IsRBTree(pRBTree));
        }
        if (hasOutput) {            
            RBTreePrintInOrder(pRBTree);
            RBTreeGenOneImage(pRBTree, "RBTree", "images/RBTree", imgCount);
            imgCount++;
        }     
    }

    ReleaseRBTree(pRBTree);
}

void PrintArr(const std::vector<long> &arr) {
    for (long x : arr) {
        printf("%ld,", x);
    }
    printf("\n");
}

int main() {
    rng.seed(static_cast<unsigned>(time(nullptr)));

    system("mkdir -p diagrams");
    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");  

    std::vector<long> nums = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    TestRBTree(nums, true, true);

#if 1
    // random inputs
    long n = 100000;
    std::vector<long> indexes;
    GenRandomIndexes(indexes, n, true);
    //PrintArr(indexes);
    TestRBTree(indexes, false, false);
#endif
    // statistics
    printf("GetLeftRotationCount(): %ld\n", GetLeftRotationCount());
    printf("GetRightRotationCount(): %ld\n", GetRightRotationCount());
    return 0;
}
