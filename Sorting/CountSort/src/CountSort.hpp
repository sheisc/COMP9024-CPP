#ifndef COUNT_SORT_HPP
#define COUNT_SORT_HPP

#include <vector>
#include "Array2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "CountSort";

void CountSort(std::vector<ArrayElementTy> &arr, long left, long right, long n);

void TestCountSort();

#endif
