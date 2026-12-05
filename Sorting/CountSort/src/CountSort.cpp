#include <cstdio>
#include <cassert>
#include <string>
#include <vector>

#include "CountSort.hpp"


static long imgCount = 0;

static const std::string IMG_FILE_NAME = std::string("images/") + SORT_ALG_NAME;


void PrintArray(const ArrayElementTy *ptr, long n) {
    for (long i = 0; i < n; i++) {
        std::printf("%ld ", static_cast<long>(ptr[i]));
    }
    std::printf("\n");
}


void CountSort(std::vector<ArrayElementTy> &arr, long left, long right, long n) {
    ArrayElementTy *ptr = arr.data();
    ArrayElementTy maxVal = ptr[0];
    assert(maxVal >= 0);
    for (long i = 1; i < n; i++) {
        assert(ptr[i] >= 0);
        if (ptr[i] > maxVal) {
            maxVal = ptr[i];
        }
    }

    // init counters (std::vector zero-initializes them and frees them automatically)
    std::vector<ArrayElementTy> counters(maxVal + 1, 0);

    // counting
    for (long i = 0; i < n; i++) {
        long val = ptr[i];
        counters[val]++;
    }

    // save the sorted elements in the array arr
    long k = 0;
    for (long i = 0; i <= maxVal; i++) {
        long count = counters[i];
        if (count) {
            ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, counters.data(), maxVal+1, 0, maxVal, i);
            imgCount++;
        }

        while (counters[i] > 0) {
            ptr[k] = i;
            k++;
            counters[i]--;                        
        }

        if (count) {
            ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, k, k-count, k-1, -1);
            imgCount++;            
        }
    }   
}


void TestCountSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {3, 5, 2, 1, 6, 4, 3, 5, 2};
    // the number of elements
    long len = static_cast<long>(arr.size());

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;   

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    CountSort(arr, 0, len - 1, len);

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
