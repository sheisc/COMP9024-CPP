#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include <vector>
#include "Array2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "MergeSort";

void MergeSort(std::vector<ArrayElementTy> &arr, long left, long right, long n);

void TestMergeSort();

#endif
