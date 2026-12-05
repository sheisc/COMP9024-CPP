#ifndef RED_BLACK_TREE_HPP
#define RED_BLACK_TREE_HPP

enum class NodeColor {
    RED,
    BLACK,
};

using TreeNodeKeyTy = long;

struct RBTreeNode {
    TreeNodeKeyTy k;
    NodeColor color;
    RBTreeNode *left;
    RBTreeNode *right;
    RBTreeNode *parent;
};


// The definition of RBTree is hidden in RedBlackTree.cpp
struct RBTree;

// The caller owns the tree and should release it via ReleaseRBTree()
RBTree *CreateRBTree();

void ReleaseRBTree(RBTree *pRBTree);

RBTreeNode *RBTreeSearch(RBTree *pRBTree, TreeNodeKeyTy k);

void RBTreeDelete(RBTree *pRBTree, TreeNodeKeyTy k);

void RBTreeInsert(RBTree *pRBTree, TreeNodeKeyTy k);

void RBTreePrintInOrder(RBTree *pRBTree);

RBTreeNode *RBTreeGetRoot(RBTree *pRBTree);

bool IsRBTree(RBTree *pRBTree);

long RBTreeBlackHeight(RBTreeNode *pNode);

long GetLeftRotationCount();

long GetRightRotationCount();

#endif
