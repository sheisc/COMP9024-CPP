#include <cstdio>
#include <string>
#include <vector>

#include "InsertionSort.hpp"


static long imgCount = 0;

static const std::string IMG_FILE_NAME = std::string("images/") + SORT_ALG_NAME;


void Swap(ArrayElementTy &a, ArrayElementTy &b) {
    ArrayElementTy tmp = a;
    a = b;
    b = tmp;
}


void PrintArray(const ArrayElementTy *ptr, long n) {
    for (long i = 0; i < n; i++) {
        std::printf("%ld ", static_cast<long>(ptr[i]));
    }
    std::printf("\n");
}


void InsertionSort(std::vector<ArrayElementTy> &arr) {
    long n = static_cast<long>(arr.size());
    ArrayElementTy *ptr = arr.data();
    for (long i = 1; i < n; i++) {
        ArrayElementTy curValue = ptr[i];
        long insPos = i;
        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, 0, i, i);
        imgCount++;
        for (long j = i - 1; j >= 0 && ptr[j] > curValue; j--) {
            ptr[j+1] = ptr[j];
            insPos = j;
        }
        ptr[insPos] = curValue;
        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, 0, i, insPos);
        imgCount++;        
    }
}


void TestInsertionSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;   

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    InsertionSort(arr);

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
