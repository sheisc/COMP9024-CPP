#ifndef BTREE2DOT_HPP
#define BTREE2DOT_HPP

#include <string>
#include "RedBlackTree.hpp"
#include "BTree.hpp"


void BTreeGenOneImage(BTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo);

/*
    2-3-4 Tree to dot
 */
void BTree2Dot(BTreeNode *root, 
               const std::string &filePath,
               const std::string &graphName,
               bool displayVisited);


#endif
