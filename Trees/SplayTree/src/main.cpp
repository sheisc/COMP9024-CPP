#include <cstdio>
#include <cstdlib>  // system()
#include <ctime>    // time()
#include <cassert>
#include <cmath>
#include <random>   // std::mt19937
#include <string>
#include <utility>  // std::swap()
#include <vector>
#include "SplayTree.hpp"

static constexpr long MAX_NUM_OF_RANDOM_KEYS = 1024 * 1024;

static long imgCount = 0;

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


/* Driver program to test above function*/
int TestSplayTree(const std::vector<long> &nums, bool hasOutput) {
    SplayTreeNode *root = CreateSplayTree();
    long max = 0;
    long n = static_cast<long>(nums.size());

    for (long i = 0; i < n; i++) {
        SplayTreeInsert(root, nums[i]);
        long depth = SplayTreeGetHeight(root);
        if (depth > max) {
            max = depth;
        }
        if (hasOutput) {
            SplayTreePrintInOrder(root);
            printf("\n");
            std::string comment = "SplayTreeInsert(" + std::to_string(nums[i]) + ")";
            SplayTreeGenOneImage(root, "SplayTree", "images/SplayTree", imgCount, comment);
            imgCount++;
        }
    }

    for (long i = 0; i < n; i++) {
        SplayTreeSearch(root, nums[i]);
        long depth = SplayTreeGetHeight(root);
        if (depth > max) {
            max = depth;
        }
        if (hasOutput) {
            SplayTreePrintInOrder(root);
            printf("\n");
            std::string comment = "SplayTreeSearch(" + std::to_string(nums[i]) + ")";
            SplayTreeGenOneImage(root, "SplayTree", "images/SplayTree", imgCount, comment);
            imgCount++;
        }
    }

    for (long i = 0; i < n; i++) {
        SplayTreeDelete(root, nums[i]);
        long depth = SplayTreeGetHeight(root);
        if (depth > max) {
            max = depth;
        }
        if (hasOutput) {
            SplayTreePrintInOrder(root);
            printf("\n");
            std::string comment = "After SplayTreeDelete(" + std::to_string(nums[i]) + ")";
            SplayTreeGenOneImage(root, "SplayTree", "images/SplayTree", imgCount, comment);
            imgCount++;
        }
    }
    // | $2^{26}$ | 81|
    printf("| $2^{%ld}$ | %ld |\n", static_cast<long>(std::log2(static_cast<double>(n))), max);
    ReleaseSplayTree(root);
    return 0;
}

int main() {
    rng.seed(static_cast<unsigned>(time(nullptr)));
    system("mkdir -p diagrams");
    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");

    std::vector<long> nums = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    TestSplayTree(nums, true);

    // random inputs    
    long n = 16;
    while (n <= MAX_NUM_OF_RANDOM_KEYS) {
        std::vector<long> indexes;
        GenRandomIndexes(indexes, n, true);
        TestSplayTree(indexes, false);
        n *= 4;
    }

    return 0;
}
