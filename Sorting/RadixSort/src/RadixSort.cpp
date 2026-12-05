#include <cstdio>
#include <cassert>
#include <string>
#include <vector>

#include "RadixSort.hpp"


static long imgCount = 0;

static const std::string IMG_FILE_NAME = std::string("images/") + SORT_ALG_NAME;


RadixInfo::RadixInfo(long n) : n(n) {
    for (long r = 0; r < DEFAULT_RADIX; r++) {
        // reserve space for n elements, count == 0
        arr[r].elements.reserve(n);
    }
}

void PrintArray(const ArrayElementTy *ptr, long n) {
    for (long i = 0; i < n; i++) {
        std::printf("%ld", static_cast<long>(ptr[i]));
        if (i < n -1) {
            std::printf(", ");
        } else {
            std::printf(" ");
        }
    }
    std::printf("\n");
}

static ArrayElementTy GetMaxValue(const ArrayElementTy *ptr, long n) {
    ArrayElementTy maxVal = ptr[0];
    
    for (long i = 0; i < n; i++) {
        assert(ptr[i] >= 0);
        if (ptr[i] > maxVal) {
            maxVal = ptr[i];
        }
    }
    return maxVal;
}

void RadixSort(std::vector<ArrayElementTy> &arr) {
    long n = static_cast<long>(arr.size());
    ArrayElementTy *ptr = arr.data();
    ArrayElementTy maxVal = GetMaxValue(ptr, n);

    RadixInfo radixInfo(n);

    long exp = 1;

    while ((maxVal / exp) > 0) {
        for (long i = 0; i < n; i++) {
            long r = (ptr[i] / exp) % DEFAULT_RADIX;
            radixInfo.arr[r].elements.push_back(ptr[i]);
        }

        long k = 0;
        for (long r = 0; r < DEFAULT_RADIX; r++) {
            for (ArrayElementTy val : radixInfo.arr[r].elements) {
                ptr[k] = val;
                k++;
            }
        }

        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, radixInfo);
        imgCount++;

        PrintArray(ptr, n);

        // reset the counters
        for (long r = 0; r < DEFAULT_RADIX; r++) {
            radixInfo.arr[r].elements.clear();
        }
        
        exp *= DEFAULT_RADIX;
    }
}


void TestRadixSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {22, 45, 308, 90, 9024, 24, 2, 64, 17, 20, 0};
    // the number of elements
    long len = static_cast<long>(arr.size());

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    RadixSort(arr);

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
