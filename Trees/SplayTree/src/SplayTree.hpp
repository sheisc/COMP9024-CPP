#ifndef SPLAY_TREE_HPP
#define SPLAY_TREE_HPP

#include <string>

using TreeNodeKeyTy = long;

struct SplayTreeNode {
    TreeNodeKeyTy k;
    SplayTreeNode *left;
    SplayTreeNode *right;
    // for speeding up calculation of tree height during testing
    long height;
};

using SplayTreeNodePtr = SplayTreeNode *;

SplayTreeNode *CreateSplayTree();

void ReleaseSplayTree(SplayTreeNode *pNode);

// In C, these functions took a SplayTreeNodePtr *pNodePtr (pointer to pointer).
// In C++, we pass the root pointer by reference instead.
void SplayTreeInsert(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k);

bool SplayTreeSearch(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k);

void SplayTreeDelete(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k);

void SplayTreePrintInOrder(SplayTreeNode *root);

void SplayTreeGenOneImage(SplayTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo, const std::string &comment);

long SplayTreeGetHeight(SplayTreeNode *root);

#endif
