#ifndef ARRAY2DOT_HPP
#define ARRAY2DOT_HPP

#include <string>
#include <vector>

using ArrayElementTy = char;

void Array2Dot(const std::string &filePath, const std::string &graphName,
               const std::vector<long> &lppsArr, const std::string &pattern, long m,
               const std::string &text, long n,
               long indexPat, long indexTxt);

void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const std::vector<long> &lppsArr, const std::string &pattern, long m,
                      const std::string &text, long n,
                      long indexPat, long indexTxt);

#endif
