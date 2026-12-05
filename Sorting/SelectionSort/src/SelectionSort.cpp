#include <cstdio>
#include <vector>
#include "SelectionSort.hpp"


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


void SelectionSort(std::vector<ArrayElementTy> &arr, long left, long right, long n) {
    ArrayElementTy *ptr = arr.data();
    for (long i = 0; i <= n - 2; i++) {
        // Elements: ptr[i], ptr[i+1], ...,  ptr[n-1]
        long minIndex = i;
        ArrayGenOneImage("SelectionSort", "images/SelectionSort", imgCount, ptr, n, i, n-1, i);
        imgCount++;
        for (long j = i + 1; j <= n - 1; j++) {
            if (ptr[j] < ptr[minIndex]) {
                minIndex = j;
            }
        }

        ArrayGenOneImage("SelectionSort", "images/SelectionSort", imgCount, ptr, n, i, n-1, minIndex);
        imgCount++; 
        Swap(ptr[i], ptr[minIndex]);
        ArrayGenOneImage("SelectionSort", "images/SelectionSort", imgCount, ptr, n, i, n-1, i);
        imgCount++;        
    }
}


void TestSelectionSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());

    ArrayGenOneImage("SelectionSort", "images/SelectionSort", imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;   

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    
    SelectionSort(arr, 0, len - 1, len);

    ArrayGenOneImage("SelectionSort", "images/SelectionSort", imgCount, 
                      arr.data(), len, -1, -1, -1);
    imgCount++;

    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

}
