#ifndef BTREE_HPP
#define BTREE_HPP

#include <string>
#include "RedBlackTree.hpp"

// 2-3-4 Tree:  a special case of a B-tree
static constexpr long NUM_OF_KEYS = 3;
static constexpr long NUM_OF_CHILDREN = 4;

using TreeNodeKeyTy = long;

struct BTreeNode {
    // one slot more than NUM_OF_KEYS
    TreeNodeKeyTy keys[NUM_OF_KEYS+1];
    BTreeNode *children[NUM_OF_CHILDREN];
    // the number of keys stored in this node
    long nk;    
    // whether this node is the leaf node
    bool leaf;
    //
    bool visited;
};

BTreeNode *CreateBTree();

void ReleaseBTree(BTreeNode *root) ;

BTreeNode *RBTreeTo234Tree(RBTreeNodePtr root);

long GetNumberOfChildren(BTreeNode *root);

// e.g., "10_20_30"
std::string GetBTreeNodeName(BTreeNode *root);

#endif
