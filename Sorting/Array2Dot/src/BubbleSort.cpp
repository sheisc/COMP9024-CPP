#include <cstdio>
#include <string>
#include <vector>

#include "BubbleSort.hpp"


static long imgCount = 0;

static const std::string IMG_FILE_NAME = std::string("images/") + SORT_ALG_NAME;

/*
    Swap the values of the two variables referred to by a and b, respectively.
    (In C, we pass pointers; in C++, references are more natural.)
 */
void Swap(ArrayElementTy &a, ArrayElementTy &b) {
    ArrayElementTy tmp = a;
    a = b;
    b = tmp;
}


/*
    void PrintArray(const ArrayElementTy *ptr, long n);

        Print the values of the n integer variables pointed to by an pointer ptr:

            ptr[0],  ptr[1],    ptr[2],    ...,  ptr[n-1]

        or 
            *ptr,   *(ptr+1),  *(ptr+2),   ...,  *(ptr + n -1)

 */
void PrintArray(const ArrayElementTy *ptr, long n) {
    for (long i = 0; i < n; i++) {
        std::printf("%ld ", static_cast<long>(ptr[i]));
    }
    std::printf("\n");
}

/*
    Bubble sort the n numbers in arr.
    The elements are sorted in an ascending order (from the least to the greatest).
 */
void BubbleSort(std::vector<ArrayElementTy> &arr) {
    long n = static_cast<long>(arr.size());
    ArrayElementTy *ptr = arr.data();
    /*
        1. iMax represents the max value of i in a pass
              (in the following "if (ptr[i] > ptr[i+1])")

        2. (n-1) passes needed in Bubble Sort
     */
    for (long iMax = n - 2; iMax >= 0; iMax--) { // (n-1) passes
        
        // printf() is quite useful in observing the behavior of a program
        std::printf("............... iMax = %ld ...............\n\n", iMax);
        PrintArray(ptr, iMax + 2);
        std::printf("\n\n");

        // i is in [0, iMax] in the current pass
        for (long i = 0; i <= iMax; i++) {
            ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                             ptr, n, 0, iMax+1, i);
            imgCount++;

            if (ptr[i] > ptr[i+1]) {
                Swap(ptr[i], ptr[i + 1]);
                std::printf("After swapping ptr[%ld] and ptr[%ld]:\n", i, i+1);
                PrintArray(ptr, iMax + 2);
                std::printf("\n");

                ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                                 ptr, n, 0, iMax+1, i);
                imgCount++;                                                        
            }
        }       
    }
}

void TestBubbleSort() {
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<ArrayElementTy> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    long len = static_cast<long>(arr.size());
    
    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                     arr.data(), len, -1, -1, -1);
    imgCount++;  

    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    BubbleSort(arr);
    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

    ArrayGenOneImage(SORT_ALG_NAME, IMG_FILE_NAME, imgCount, 
                     arr.data(), len, -1, -1, -1);
    imgCount++;

}
