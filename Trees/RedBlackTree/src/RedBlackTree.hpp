#ifndef RED_BLACK_TREE_HPP
#define RED_BLACK_TREE_HPP

// Node value
struct NodeValue {
    // e.g, "9000", "Node A", "Node B"
    // std::string name;
    // value of an integer, e.g., 2024
    long numVal;
};


enum class NodeColor {
    RED,    // 0
    BLACK,  // 1
};

struct RBTreeNode {
    // left subtree
    RBTreeNode *left;
    // right subtree
    RBTreeNode *right;
    // red or black
    NodeColor color;
    //The value of a binary tree node:
    NodeValue value; 

    // For testing and algorithm visualization
    // Speed up CheckRBTree()
    int blackHeight;
    // whether this node has been visited
    bool visited;          
};

// The tree owns its nodes; they are released by ReleaseRBTree().
using RBTreeNodePtr = RBTreeNode *;

using NodeVisitor = void (*)(RBTreeNodePtr pNode);

/////////////////////////////////// Red Black Tree ///////////////////////////////////////////

RBTreeNodePtr CreateRBTree();

void ReleaseRBTree(RBTreeNodePtr root);

void InOrderTraversal(RBTreeNodePtr root, NodeVisitor visit);

// In C, pRoot/pNodePtr/pCnt were pointers; in C++ we pass them by reference.
void RBTreeInsert(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, long numVal, const char *nodeName, long &cnt);

//
// RBTreeNodePtr RBTreeSearch(RBTreeNodePtr root, long numVal);

//
void RBTreeDelete(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, long numVal, long &cnt);

bool IsRBTree(RBTreeNodePtr root);

bool hasRedLeft(RBTreeNodePtr pNode);
bool hasBlackLeft(RBTreeNodePtr pNode);
bool hasRedRight(RBTreeNodePtr pNode);
bool hasBlackRight(RBTreeNodePtr pNode);

long RBTreeBlackHeight(RBTreeNode *pNode);

void RBTreeResetBlackHeight(RBTreeNode *pNode);

// for debugging
void SetIntermediateImages(bool enableState);

// Ignore node color
long RBTreeGetRealHeight(RBTreeNode *pNode);

#endif
