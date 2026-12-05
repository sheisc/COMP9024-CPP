#include <cstdio>
#include <vector>

/*
    Swap the values of the two integer variables pointed to by pa and pb, respectively.  

    (In C++, we could also use references: void Swap(int &a, int &b),
     or simply std::swap(a, b). Pointers are kept here for teaching.)
 */
void Swap(int *pa, int *pb) {
    int tmp = *pa;
    *pa = *pb;
    *pb = tmp;
}

/*
  Why Swap2(int a, int b) doesn't work?

    Only the values of the two parameters a and b are swapped.

 */
void Swap2(int a, int b) {
    std::printf("a = %d, b = %d\n", a, b);
    int tmp = a;
    a = b;
    b = tmp;
    std::printf("a = %d, b = %d\n", a, b);
}

/*
    void PrintArray(const int *ptr, int n);

        Print the values of the n integer variables pointed to by an pointer ptr:

            ptr[0],  ptr[1],    ptr[2],    ...,  ptr[n-1]

        or 
            *ptr,   *(ptr+1),  *(ptr+2),   ...,  *(ptr + n -1)

 */
void PrintArray(const int *ptr, int n) {
    for (int i = 0; i < n; i++) {
        std::printf("%d ", ptr[i]);
    }
    std::printf("\n");
}

/*
    Bubble sort the n numbers pointed to by ptr.
    The elements are sorted in an ascending order (from the least to the greatest).
 */
void BubbleSort(int *ptr, int n) {
    /*
        1. iMax represents the max value of i in a pass
              (in the following "if (ptr[i] > ptr[i+1])")

        2. (n-1) passes needed in Bubble Sort
     */
    for (int iMax = n - 2; iMax >= 0; iMax--) { // (n-1) passes
        
        // printf() is quite useful in observing the behavior of a program
        std::printf("............... iMax = %d ...............\n\n", iMax);
        PrintArray(ptr, iMax + 2);
        std::printf("\n\n");

        // i is in [0, iMax] in the current pass
        for (int i = 0; i <= iMax; i++) {
            if (ptr[i] > ptr[i+1]) {
                Swap(ptr + i, ptr + i + 1);

                std::printf("After swapping ptr[%d] and ptr[%d]:\n", i, i+1);
                PrintArray(ptr, iMax + 2);
                std::printf("\n");
            }
        }       
    }
}

int main() {    
    // Let the C++ compiler determine the number of array elements for us.
    std::vector<int> arr = {30, 50, 20, 10, 60, 40};
    // the number of elements
    int len = static_cast<int>(arr.size());
    
    std::printf("Before sorting:\n");
    PrintArray(arr.data(), len);
    BubbleSort(arr.data(), len);
    std::printf("After sorting:\n");
    PrintArray(arr.data(), len);

    std::printf("\n\nWhy Swap2(i, j) doesn't work?\n\n");
    int i = 20, j = 24;
    std::printf("i = %d, j = %d\n\n", i, j);
    std::printf("\nSwap2(i, j)\n");
    // The values of i and j are passed.
    Swap2(i, j);
    std::printf("i = %d, j = %d\n\n", i, j);
    return 0;
}
