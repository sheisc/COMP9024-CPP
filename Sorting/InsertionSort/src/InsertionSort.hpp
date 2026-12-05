#ifndef INSERTION_SORT_HPP
#define INSERTION_SORT_HPP

#include <vector>
#include "Array2Dot.hpp"

constexpr const char *SORT_ALG_NAME = "InsertionSort";

void InsertionSort(std::vector<ArrayElementTy> &arr);

void TestInsertionSort();

#endif
