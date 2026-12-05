#include <cstdio>
#include <cstdlib>      // system()
#include <ctime>        // time()
#include <cassert>
#include <random>       // std::mt19937
#include <utility>      // std::swap()
#include <vector>
#include <iterator>     // std::size()
#include "BPlusTree.hpp"
#include "BPlusTree2Dot.hpp"

// At least md-way 
constexpr long BPlusTree_MINIMUM_DEGREE = 2;


/* 
    Randomly generate n integers in {0, 1, 2, ..., n-1} and store them in indexes one by one.
 */
void GenRandomIndexes(std::vector<long> &indexes, long n) {
    // In C, srandom(time(NULL)) and random() are used.
    static std::mt19937 rng(static_cast<unsigned>(time(nullptr)));
    assert(n > 0);
    indexes.resize(n);
    // Generate a sorted list {0, 1, 2, ..., n-1}
    for (long i = 0; i < n; i++) {
        indexes[i] = i;
    }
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


static void TestBPlusTree(long md, const long *randKeys1, const long *randKeys2, long n) {
    std::unique_ptr<BPlusTree> pBPlusTree = CreateBPlusTree(md);
    long max = 0;
    // insert + traverse + range query
    for (long i = 0; i < n; i++) {
        if constexpr (USE_KEY_VALUE_GAP_FOR_TESTING) {
            BPlusTreeInsert(pBPlusTree.get(), randKeys1[i], randKeys1[i] + KEY_VALUE_GAP_FOR_TESTING);
        } else {
            BPlusTreeInsert(pBPlusTree.get(), randKeys1[i], randKeys1[i]);         
        }
        BPlusTreeTraverse(pBPlusTree.get());
        if (max < randKeys1[i]) {
            max = randKeys1[i];
        }
        BPlusTreeRangeQuery(pBPlusTree.get(), 0, max);      
    }
 
    // delete + traverse + range query
    for (long i = 0; i < n; i++) {
        BPlusTreeDelete(pBPlusTree.get(), randKeys2[i]);
        BPlusTreeTraverse(pBPlusTree.get());
        BPlusTreeRangeQuery(pBPlusTree.get(), 0, max);      
    }    
    ReleaseBPlusTree(pBPlusTree);
}

constexpr long MAX_N = 100000;

void PrintArr(const long *arr, long n) {
    for (long i = 0; i < n; i++) {
        printf("%ld, ", arr[i]);
    }
    printf("\n");
}

int main() { 
    // BPlusTreeValueTy represents the data pointer (e.g. page/block offset), not DB record itself 
    static_assert(sizeof(BPlusTreeValueTy) <= sizeof(BPlusTreeNode *));

    [[maybe_unused]] int ret = system("mkdir -p diagrams");
    // create a sub-directory 'images' (if it is not present) in the current directory
    ret = system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    ret = system("rm -f images/*.dot images/*.png");
     
    //

#if 0
    long arr1[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    TestBPlusTree(BPlusTree_MINIMUM_DEGREE, arr1, arr1, std::size(arr1));

    long n = 20;
    std::vector<long> arr(n);
    for (long i = 0; i < n; i++) {
        arr[i] = i + 1;
    }
    TestBPlusTree(BPlusTree_MINIMUM_DEGREE, arr.data(), arr.data(), n);    

    long randKeys1[] = {5, 9, 3, 0, 8, 1, 2, 7, 6, 4};
    long randKeys2[] = {1, 5, 6, 7, 3, 0, 2, 9, 8, 4};    
    TestBPlusTree(BPlusTree_MINIMUM_DEGREE, randKeys1, randKeys2, std::size(randKeys1));    
#endif

    long arr2[] = {50, 20, 10, 30, 40, 70, 60, 100, 90, 80};
    TestBPlusTree(BPlusTree_MINIMUM_DEGREE, arr2, arr2, std::size(arr2));

    if constexpr (ENABLE_OUT_OF_ORDER_TEST) {
        for (long md = 2; md <= 256; md *= 2) {
            for (long n = 10; n <= MAX_N; n *= 10) {
                printf("md = %ld, n = %ld\n", md, n);
                std::vector<long> randKeys1;
                GenRandomIndexes(randKeys1, n);
                //PrintArr(randKeys1.data(), n);

                std::vector<long> randKeys2;
                GenRandomIndexes(randKeys2, n);
                //PrintArr(randKeys2.data(), n);

                TestBPlusTree(md, randKeys1.data(), randKeys2.data(), n);
            }
        }
    }
    return 0;
}
