#ifndef RBTREE2DOT_HPP
#define RBTREE2DOT_HPP

#include <string>
#include "RedBlackTree.hpp"

void RBTreeGenOneImage(RBTreeNodePtr root, const std::string &graphName, const std::string &fileName, long seqNo, const std::string &comment, long nodeKey);

void RedBlackTree2Dot(RBTreeNodePtr root, 
               const std::string &filePath,
               const std::string &graphName,
               bool displayVisited,
               const std::string &comment,
               long nodeKey);

#endif
