#ifndef RADIX_SORT_HPP
#define RADIX_SORT_HPP

#include <array>
#include <vector>
#include "Array2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "RadixSort";

// DEFAULT_RADIX can be 2, 8, 10, ...
constexpr long DEFAULT_RADIX = 10;

struct DigitBucket {
    // for storing n elements at most, where n is specified in RadixInfo;
    // elements.size() is the actual number of elements stored (the 'count' in C)
    std::vector<ArrayElementTy> elements;
};

struct RadixInfo {
    std::array<DigitBucket, DEFAULT_RADIX> arr;
    // for sorting n elements
    long n;

    // CreateRadixInfo() in C
    explicit RadixInfo(long n);
    // ReleaseRadixInfo() in C is not needed: std::vector releases its memory automatically (RAII)
};

void RadixSort(std::vector<ArrayElementTy> &arr);

void TestRadixSort();

#endif
