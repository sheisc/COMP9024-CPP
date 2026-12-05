#include <cstdio>
#include <string>
#include <vector>

#include "HeapSort.hpp"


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


/*
    Heapify a subtree at index i.
 */
static void Heapify(ArrayElementTy *ptr, long n, long i) {
    long maxIndex = i;  
  
    long leftIndex = 2 * i + 1;
    long rightIndex = 2 * i + 2;

    // left child
    if (leftIndex < n && ptr[leftIndex] > ptr[maxIndex]) {
        maxIndex = leftIndex;
    }

    // right child
    if (rightIndex < n && ptr[rightIndex] > ptr[maxIndex]) {
        maxIndex = rightIndex;
    }

    if (i != maxIndex) {
        // Now the max value is at index i
        Swap(ptr[i], ptr[maxIndex]);    
        // Recursively heapify the sub-subtree at maxIndex
        Heapify(ptr, n, maxIndex);
    }
}

void HeapSort(std::vector<ArrayElementTy> &arr) {
    long n = static_cast<long>(arr.size());
    ArrayElementTy *ptr = arr.data();
    /*
        build a max heap

        (n / 2 - 1) * 2 + 1  = n - 1,  the index of the last element
     */
    for (long i = n / 2 - 1; i >= 0; i--) {
        HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, i);
        imgCount++;
        Heapify(ptr, n, i);
        HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, n, i);
        imgCount++;
    }

    for (long i = n - 1; i > 0; i--) {
        // move the max value to the end
        Swap(ptr[0], ptr[i]);
        HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, i+1, 0);
        imgCount++;

        HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, i, 0);
        imgCount++;
        // heapify the tree at index 0, with i elements
        Heapify(ptr, i, 0);
        HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, ptr, i, 0);
        imgCount++;
    }       
}


void TestHeapSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());

    HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, arr.data(), len, -1);
    imgCount++;   

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    HeapSort(arr);

    HeapGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, arr.data(), len, -1);
    imgCount++; 

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
