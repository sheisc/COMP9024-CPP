#include <cstdio>
#include "SplayTree.hpp"

static constexpr long ILLEGAL_TREE_HEIGHT = -1;

/////////////////////////////// SplayTree ///////////////////////////////////////////
enum class SPLAY_TREE_OPERATION {
    SPLAY_TREE_SEARCH,
    SPLAY_TREE_INSERT,
    SPLAY_TREE_DELETE,
};


static SplayTreeNode *CreateSplayTreeNode(TreeNodeKeyTy k) {
    return new SplayTreeNode{k, nullptr, nullptr, ILLEGAL_TREE_HEIGHT};
}

static void FreeOneNode(SplayTreeNode *pNode) {
    delete pNode;
}

SplayTreeNode *CreateSplayTree() {
    return nullptr;
}

void ReleaseSplayTree(SplayTreeNode *pNode) {
    if (pNode) {
        ReleaseSplayTree(pNode->left);
        ReleaseSplayTree(pNode->right);
        FreeOneNode(pNode);
    }
}

static void UpdateHeight(SplayTreeNode *pNode) {
    if (pNode) {
        long max = 0;
        if (pNode->left && pNode->left->height > max) {
            max = pNode->left->height;
        }
        if (pNode->right && pNode->right->height > max) {
            max = pNode->right->height;
        }
        pNode->height = max + 1;
    }
}

/*
------------------------------------------------------------------------
  Before rotation                           After right rotation
------------------------------------------------------------------------
       nodePtr                                  nodePtr
          .                                        .
          .                                        .
          .                                        .
          V                                        V
        NodeC                                    NodeA
       /                                         /    \
    NodeA                                     Node0   NodeC
    /   \                                             /
 Node0   NodeB (or NULL)                            NodeB (or NULL)
------------------------------------------------------------------------
 */
void SplayTreeRightRotate(SplayTreeNodePtr &nodePtr) {
    SplayTreeNodePtr pNodeC = nodePtr;
    SplayTreeNodePtr pNodeA = pNodeC->left;
    SplayTreeNodePtr pNodeB = pNodeA->right;

    pNodeA->right = pNodeC;
    pNodeC->left = pNodeB;
    UpdateHeight(pNodeC);
    UpdateHeight(pNodeA);    
    // Let nodePtr point to NodeA
    nodePtr = pNodeA;
}

/*
-----------------------------------------------------------------------
  Before rotation                After left rotation
-----------------------------------------------------------------------
       nodePtr                      nodePtr
          .                             .
          .                             .
          .                             .
          V                             V
        NodeA                         NodeC
            \                         /   \
           NodeC                  NodeA   Node0
           /   \                      \
       NodeB   Node0                  NodeB
     (or NULL)                        (or NULL)
-----------------------------------------------------------------------
 */
void SplayTreeLeftRotate(SplayTreeNodePtr &nodePtr) {
    SplayTreeNodePtr pNodeA = nodePtr;
    SplayTreeNodePtr pNodeC = pNodeA->right;
    SplayTreeNodePtr pNodeB = pNodeC->left;

    pNodeC->left = pNodeA;
    pNodeA->right = pNodeB;
    UpdateHeight(pNodeA);
    UpdateHeight(pNodeC);
    // Let nodePtr point to NodeC
    nodePtr = pNodeC;
}

/*
    Splay() acts like a standard BST search(),
    but performs insertions, deletions, and rotations during stack unwinding in recursion.
 */
static void Splay(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k, SPLAY_TREE_OPERATION operation) {    
    if (nodePtr == nullptr) {
        if (operation == SPLAY_TREE_OPERATION::SPLAY_TREE_INSERT) {
            nodePtr = CreateSplayTreeNode(k);
        }
        return;
    }
    SplayTreeNode *root = nodePtr;
    //
    if (root->k == k) {
        // Found one
        if (operation == SPLAY_TREE_OPERATION::SPLAY_TREE_DELETE) {
            if (root->left == nullptr) { // case 00 and case 01
                nodePtr = root->right;                
            } else { // case 10 and case 11
                /*
                    k is larger than any key in the subtree pointed to by root->left.
                    So after Splay(root->left, k), the updated subtree root->left
                    will have no right child tree.
                    Then we can delete the node and merge its two subtrees.
                */            
                Splay(root->left, k, SPLAY_TREE_OPERATION::SPLAY_TREE_DELETE);
                root->left->right = root->right;                
                nodePtr = root->left;                
            }
            FreeOneNode(root);
        }
    } else if ((root->k) > k) {
        if (root->left == nullptr) {
            if (operation == SPLAY_TREE_OPERATION::SPLAY_TREE_INSERT) {
                root->left = CreateSplayTreeNode(k);                
            } else {
                return;
            }
        }
        Splay(root->left, k, operation);
        // when operation == SPLAY_TREE_DELETE, root->left might be nullptr after Splay()
        if (root->left != nullptr) {
            SplayTreeRightRotate(nodePtr);
        }
    } else {
        if (root->right == nullptr) {
            if (operation == SPLAY_TREE_OPERATION::SPLAY_TREE_INSERT) {
                root->right = CreateSplayTreeNode(k);
            } else {
                return;
            }
        }
        Splay(root->right, k, operation);
        // when operation == SPLAY_TREE_DELETE, root->right might be nullptr after Splay()
        if (root->right != nullptr) {
            SplayTreeLeftRotate(nodePtr);
        }
    }
}

void SplayTreeInsert(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k) {
    Splay(nodePtr, k, SPLAY_TREE_OPERATION::SPLAY_TREE_INSERT);
}

bool SplayTreeSearch(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k) {
    Splay(nodePtr, k, SPLAY_TREE_OPERATION::SPLAY_TREE_SEARCH);
    SplayTreeNode *root = nodePtr;
    return root && (root->k == k);
}

void SplayTreeDelete(SplayTreeNodePtr &nodePtr, TreeNodeKeyTy k) {
    Splay(nodePtr, k, SPLAY_TREE_OPERATION::SPLAY_TREE_DELETE);  
}

void SplayTreePrintInOrder(SplayTreeNode *root) {
    if (root != nullptr) {
        SplayTreePrintInOrder(root->left);
        printf("%ld ", root->k);
        SplayTreePrintInOrder(root->right);
    }
}

long SplayTreeGetHeight(SplayTreeNode *root) {
    if (root == nullptr) {
        return 0;
    } else {
        if (root->height != ILLEGAL_TREE_HEIGHT) {
            return root->height;
        }
        long leftDepth = SplayTreeGetHeight(root->left);
        long rightDepth = SplayTreeGetHeight(root->right);
        long max = leftDepth > rightDepth ? leftDepth : rightDepth;
        root->height = max + 1;
        return max + 1;
    }
}
