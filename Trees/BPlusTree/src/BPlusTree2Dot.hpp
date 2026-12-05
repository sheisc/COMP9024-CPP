#ifndef BPLUSTREE2DOT_HPP
#define BPLUSTREE2DOT_HPP

#include <string>
#include "BPlusTree.hpp"


void BPlusTreeGenOneImage(const BPlusTree *pBPlusTree, const std::string &graphName, const std::string &fileName, long seqNo);

/*
    Convert a BPlusTree to a dot file
 */
void BPlusTree2Dot(const BPlusTree *pBPlusTree, const std::string &filePath, const std::string &graphName, bool displayVisited);

#endif
