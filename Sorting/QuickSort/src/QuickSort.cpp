#include <cstdio>
#include <vector>
#include "QuickSort.hpp"


static long imgCount = 0;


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
    Given an array, one element is chosen and others are partitioned 
    into two subsets:
    (1) those less than the partition element
    (2) those greater than or equal to it

    The same process is then applied recursively to the two subsets.

    When a subset has fewer than two elements, 
    it doesn't need any sorting; this stops the recursion.

 */
void QuickSort(std::vector<ArrayElementTy> &arr, long left, long right, long n) {
    if (left >= right) {
        return;
    }
    ArrayElementTy *ptr = arr.data();
    long pivot = (left + right) / 2;
    
    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, ptr, n, left, right, pivot);
    imgCount++;
    
    // move partition element to ptr[left]
    Swap(ptr[left], ptr[pivot]);
    
    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, ptr, n, left, right, left);
    imgCount++;
    
    long last = left;
    
    // partitionElement, [smaller elements],  [elements larger or equal to]
    for (long i = left + 1; i <= right; i++) {    
        if (ptr[i] < ptr[left]) {
            last++;
            Swap(ptr[last], ptr[i]);
        }
    }
    
    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, ptr, n, left, right, left);
    imgCount++;
    
    // [smaller elements],  partitionElement, [elements larger or equal to]
    Swap(ptr[left], ptr[last]);
    
    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, ptr, n, left, right, last);
    imgCount++;    
    //
    QuickSort(arr, left, last - 1, n);
    QuickSort(arr, last + 1, right, n);
}


void TestQuickSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());
    
    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, arr.data(), len, -1, -1, -1);
    imgCount++;

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    QuickSort(arr, 0, len - 1, len);

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

    ArrayGenOneImage("QuickSort", "images/QuickSort", imgCount, arr.data(), len, -1, -1, -1);
    imgCount++;    

}
