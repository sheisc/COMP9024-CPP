#ifndef HEAP2DOT_HPP
#define HEAP2DOT_HPP

#include <string>

using ArrayElementTy = long;

void Heap2Dot(const ArrayElementTy *ptr,
              long n, 
              long root,
              const std::string &filePath,
              const std::string &graphName);
               

void HeapGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                     const ArrayElementTy *arr, long n, long root);

#endif
