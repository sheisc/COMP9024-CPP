#ifndef ARRAY2DOT_HPP
#define ARRAY2DOT_HPP

#include <string>

using ArrayElementTy = long;

struct RadixInfo;

void Array2Dot(const std::string &filePath,
               const std::string &graphName,
               const RadixInfo &radixInfo);
               
void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo, 
                      const RadixInfo &radixInfo);

#endif
