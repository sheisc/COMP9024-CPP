#include <cstdio>
#include <string>
#include <vector>

#include "MergeSort.hpp"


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


static void DoMerge(ArrayElementTy *ptr, ArrayElementTy *tmp, long left, long middle, long right, long n) {
    long i = left;
    long j = middle + 1;
    long k = left;

    // copy dst[] to tmp[]
    for (long t = left; t <= right; t++) {
        tmp[t] = ptr[t];
    }
    // merging
    while (i <= middle && j <= right) {
        if (tmp[i] <= tmp[j]) {
            ptr[k] = tmp[i];
            i++;
            k++;
        } else {
            ptr[k] = tmp[j];
            j++;
            k++;            
        }
    }
    //
    while (i <= middle) {
        ptr[k] = tmp[i];
        i++;
        k++;
    }
    // 
    while (j <= right) {
        ptr[k] = tmp[j];
        j++;
        k++;
    }
}


static void RecurMergeSort(ArrayElementTy *ptr, ArrayElementTy *tmp, long left, long right, long n) {
    if (left < right) {
        long middle = (left + right) / 2;
        RecurMergeSort(ptr, tmp, left, middle, n);

        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, left, middle, -1);
        imgCount++;

        RecurMergeSort(ptr, tmp, middle + 1, right, n);

        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, middle + 1, right, -1);
        imgCount++;

        //Post-order traversal
        DoMerge(ptr, tmp, left, middle, right, n);        
       
    }
}

void MergeSort(std::vector<ArrayElementTy> &arr, long left, long right, long n) {
    if (left < right) {
        // the temporary buffer is released automatically (RAII)
        std::vector<ArrayElementTy> tmp(n);
        RecurMergeSort(arr.data(), tmp.data(), left, right, n);

        ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, arr.data(), n, left, right, -1);
        imgCount++;
    }
}


void TestMergeSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;   

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    MergeSort(arr, 0, len - 1, len);

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
