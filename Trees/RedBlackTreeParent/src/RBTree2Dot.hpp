#ifndef RBTREE2DOT_HPP
#define RBTREE2DOT_HPP

#include <string>
#include "RedBlackTree.hpp"


void RBTreeGenOneImage(RBTree *pRBTree, const std::string &graphName, const std::string &fileName, long seqNo);

void RedBlackTree2Dot(RBTree *pRBTree, const std::string &filePath, const std::string &graphName, bool displayVisited);


#endif
