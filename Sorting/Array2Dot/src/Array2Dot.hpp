#ifndef ARRAY2DOT_HPP
#define ARRAY2DOT_HPP

#include <string>

using ArrayElementTy = long;

void Array2Dot(const std::string &filePath,
               const std::string &graphName,
               const ArrayElementTy *arr, long n, long left, long right, long index);

void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const ArrayElementTy *arr, long n, long left, long right, long index);

#endif
