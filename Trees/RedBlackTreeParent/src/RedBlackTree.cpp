#include <cassert> // assert()
#include <cstdio>  // printf() and snprintf()
#include <utility> // std::swap()
#include "RedBlackTree.hpp"

//////////////////////////////// RBTreeNode //////////////////////////////////////////////////////

static RBTreeNode *CreateRBTreeNode(TreeNodeKeyTy k, NodeColor c) {
    RBTreeNode *pNode = new RBTreeNode{k, c, nullptr, nullptr, nullptr};
    return pNode;
}

static void ReleaseRBTreeNode(RBTreeNode *pNode) {
    if (pNode) {
        ReleaseRBTreeNode(pNode->left);
        ReleaseRBTreeNode(pNode->right);
        delete pNode;
    }
}

static bool RBTreeNodeHasRedChild(RBTreeNode *pNode) {
    return (pNode->left && pNode->left->color == NodeColor::RED) || (pNode->right && pNode->right->color == NodeColor::RED);
}

static bool RBTreeNodeIsOnLeft(RBTreeNode *pNode) {
    assert(pNode->parent);
    return pNode->parent->left == pNode;
}

// FIXME: if the node has a value, both the key-value pair should be swapped.
static void RBTreeNodeSwapKeys(RBTreeNode *pNode1, RBTreeNode *pNode2) {
    std::swap(pNode1->k, pNode2->k);
}

static RBTreeNode *RBTreeNodeGetSuccessor(RBTreeNode *pNode) {
    RBTreeNode *cur = pNode;
    while (cur->left) {
        cur = cur->left;
    }
    return cur;
}

static RBTreeNode *RBTreeNodeGetSibling(RBTreeNode *pNode) {
    if (pNode->parent == nullptr) {
        return nullptr;
    }
    
    if (RBTreeNodeIsOnLeft(pNode)) {
        return pNode->parent->right;
    } else {
        return pNode->parent->left;
    }
}

static RBTreeNode *RBTreeNodeGetUncle(RBTreeNode *pNode) {
    if (!pNode->parent ||!(pNode->parent->parent)) {
        return nullptr;
    }

    if (RBTreeNodeIsOnLeft(pNode->parent)) {
        return pNode->parent->parent->right;
    } else {
        return pNode->parent->parent->left;
    }
}

//////////////////////////////// RBTree  /////////////////////////////////////////////////////////

struct RBTree {
    RBTreeNode *root = nullptr;
};

RBTreeNode *RBTreeGetRoot(RBTree *pRBTree) {
    return pRBTree->root;
}


RBTree *CreateRBTree() {
    return new RBTree;
}

void ReleaseRBTree(RBTree *pRBTree) {
    if (pRBTree->root) {
        ReleaseRBTreeNode(pRBTree->root);        
    }
    delete pRBTree;
}

static long leftRotationCount = 0;

static long rightRotationCount = 0;

long GetLeftRotationCount() {
    return leftRotationCount;
}

long GetRightRotationCount() {
    return rightRotationCount;
}

/*
    -----------------------------------------------------------------------
      Before rotation                After left rotation
    -----------------------------------------------------------------------
              .                             .
              .                             .
              .                             .
              V                             V
            NodeA                         NodeC
                \                         /   \
               NodeC                  NodeA   Node0
               /   \                      \
           NodeB   Node0                  NodeB
         (or nullptr)                        (or nullptr)
    -----------------------------------------------------------------------    
 */
static void RBTreeLeftRotate(RBTree *pRBTree, RBTreeNode *pNode) {
    RBTreeNode *pNodeA = pNode;
    RBTreeNode *pNodeC = pNodeA->right;
    RBTreeNode *pNodeB = pNodeC->left;
    // pRBTree->root
    if (pNodeA == pRBTree->root) {
        pRBTree->root = pNodeC;
    }
    // pNodeC
    pNodeC->parent = pNodeA->parent;
    pNodeC->left = pNodeA;
    if (pNodeA->parent) {
        if (RBTreeNodeIsOnLeft(pNodeA)) {
            pNodeA->parent->left = pNodeC;
        } else {
            pNodeA->parent->right = pNodeC;
        }
    }
    // pNodeA
    pNodeA->parent = pNodeC;
    pNodeA->right = pNodeB;
    // pNodeB, if it is not nullptr
    if (pNodeB) {
        pNodeB->parent = pNodeA;
    }
    leftRotationCount++;
}

/*
    ------------------------------------------------------------------------
      Before rotation                           After right rotation
    ------------------------------------------------------------------------
              .                                        .
              .                                        .
              .                                        .
              V                                        V
            NodeC                                    NodeA
           /                                         /    \
        NodeA                                     Node0   NodeC
        /   \                                             /
     Node0   NodeB (or nullptr)                            NodeB (or nullptr)
    ------------------------------------------------------------------------
 */
static void RBTreeRightRotate(RBTree *pRBTree, RBTreeNode *pNode) {
    RBTreeNode *pNodeC = pNode;
    RBTreeNode *pNodeA = pNodeC->left;
    RBTreeNode *pNodeB = pNodeA->right;    
    // pRBTree->root
    if (pNodeC == pRBTree->root) {
        pRBTree->root = pNodeA;
    }
    // pNodeA
    pNodeA->parent = pNodeC->parent;
    if (pNodeC->parent) {
        if (RBTreeNodeIsOnLeft(pNodeC)) {
            pNodeC->parent->left = pNodeA;
        } else {
            pNodeC->parent->right = pNodeA;
        }
    }
    pNodeA->right = pNodeC;
    // pNodeC
    pNodeC->parent = pNodeA;
    pNodeC->left = pNodeB;
    // pNodeB
    if (pNodeB) {
        pNodeB->parent = pNodeC;
    }
    rightRotationCount++;
}

/*
    pNode is either the newly-inserted red node or a grandparent converted from black to red 
    in fixing its grandchild's red-uncle red-red violation.
 */
static void RBTreeFixRedRed(RBTree *pRBTree, RBTreeNode *pNode) {
    if (pNode == pRBTree->root) {
        pNode->color = NodeColor::BLACK;
        return;
    }

    RBTreeNode *parent = pNode->parent;

    if (parent->color == NodeColor::RED) {
        RBTreeNode *grandParent = pNode->parent->parent;
        RBTreeNode *uncle = RBTreeNodeGetUncle(pNode);        
        if (uncle && uncle->color == NodeColor::RED) { // red uncle
            parent->color = NodeColor::BLACK;
            uncle->color = NodeColor::BLACK;
            grandParent->color = NodeColor::RED;
            RBTreeFixRedRed(pRBTree, grandParent);
        } else { // black uncle (null is treated as black)
            if (RBTreeNodeIsOnLeft(parent)) {
                if (RBTreeNodeIsOnLeft(pNode)) {
                    /*
                        Left-Left
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (one rotation + recoloring)
                        ------------------------------------------------------------------------
                             grandParent (black)                         parent(black) 
                               /                                         /    \
                            parent (red)                       pNode (red)  grandParent(red)           
                            /                                               
                         pNode (red)                            
                        ------------------------------------------------------------------------               
                     */
                    RBTreeRightRotate(pRBTree, grandParent);
                    parent->color = NodeColor::BLACK;
                    grandParent->color = NodeColor::RED;
                } else {
                    /*
                        Left-Right
                        ------------------------------------------------------------------------
                          Before fixing                  After fixing (two rotations + recoloring)
                        ------------------------------------------------------------------------
                             grandParent (black)                       pNode (black) 
                               /                                         /    \
                            parent (red)                       parent(red)    grandParent(red)           
                               \                                            
                               pNode (red)                            
                        ------------------------------------------------------------------------               
                     */
                    RBTreeLeftRotate(pRBTree, parent);
                    RBTreeRightRotate(pRBTree, grandParent);
                    pNode->color = NodeColor::BLACK;
                    grandParent->color = NodeColor::RED;
                }
            } else {
                if (RBTreeNodeIsOnLeft(pNode)) {
                    /*
                        Right-Left
                        ------------------------------------------------------------------------
                          Before fixing                  After fixing (two rotations + recoloring)
                        ------------------------------------------------------------------------
                             grandParent (black)                        pNode (black) 
                                   \                                         /    \
                                 parent (red)                   grandParent(red)   parent(red)           
                                  /                                           
                               pNode (red)                            
                        ------------------------------------------------------------------------               
                     */
                    RBTreeRightRotate(pRBTree, parent);
                    RBTreeLeftRotate(pRBTree, grandParent);
                    pNode->color = NodeColor::BLACK;
                    grandParent->color = NodeColor::RED;
                } else {
                    /*
                        Right-Right
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (one rotation + recoloring)
                        ------------------------------------------------------------------------
                             grandParent (black)                         parent(black) 
                                   \                                         /    \
                                  parent (red)                 grandParent(red)   pNode (red)             
                                     \                                               
                                    pNode (red)                            
                        ------------------------------------------------------------------------               
                     */
                    RBTreeLeftRotate(pRBTree, grandParent);
                    parent->color = NodeColor::BLACK;
                    grandParent->color = NodeColor::RED;
                }
            }
        }
    }
}

/*
    pNode points to a node marked as double black indicating where the imbalance occurs.
    It can either be the node to be deleted or its ancestor when the imbalance propagated 
    from bottom to up.
 */
static void RBTreeFixDoubleBlack(RBTree *pRBTree, RBTreeNode *pNode) {   
    if (pNode == pRBTree->root) {
        return;
    } 

    RBTreeNode *sibling = RBTreeNodeGetSibling(pNode);
    RBTreeNode *parent = pNode->parent;

    assert(sibling != nullptr);
    assert(pNode->color == NodeColor::BLACK);
    if (sibling->color == NodeColor::RED) {
        /*
            Since pNode is black and sibling is red, we have the following constraints.

            1 sibling must have two black nephews (not nullptr)
            2 parent is NodeColor::BLACK
         */
        assert(parent->color == NodeColor::BLACK);        
        assert(sibling->left && sibling->left->color == NodeColor::BLACK);
        assert(sibling->right && sibling->right->color == NodeColor::BLACK);   
        if (RBTreeNodeIsOnLeft(sibling)) {
            /*
                ------------------------------------------------------------------------
                  Before fixing                 After fixing (one rotation + recoloring)
                ------------------------------------------------------------------------
                       parent (B)                              sibling (B)
                        /    \                                 /    \
                 sibling (R)  pNode (B)                           parent (R)              
                       \                                             /    \
                    nephew (B)                                 nephew (B)   pNode (B)
                ------------------------------------------------------------------------               
             */              
            RBTreeRightRotate(pRBTree, parent);
        } else {
            /*
                ------------------------------------------------------------------------
                  Before fixing                 After fixing (one rotation + recoloring)
                ------------------------------------------------------------------------
                      parent (B)                                  sibling (B)
                       /    \                                     /    
                 pNode (B)    sibling (R)                   parent (R)              
                             /                                 /  \
                          nephew (B)                   pNode (B)   nephew (B)
                ------------------------------------------------------------------------               
             */                          
            RBTreeLeftRotate(pRBTree, parent);
        }
        parent->color = NodeColor::RED;
        sibling->color = NodeColor::BLACK;
        /*
            After left/right rotation, 
            the red-sibling problem has been converted to the black-sibling and red-parent problem.
         */
        RBTreeFixDoubleBlack(pRBTree, pNode);
    } else {
        if (RBTreeNodeHasRedChild(sibling)) {
            // the imbalance of black height can be fixed locally
            RBTreeNode *nephew = nullptr;
            if (sibling->left && sibling->left->color == NodeColor::RED) {
                nephew = sibling->left;
                // one red nephew is on the sibling's left (one or two red nephews)
                if (RBTreeNodeIsOnLeft(sibling)) {
                    /*
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (one rotation + recoloring)
                        ------------------------------------------------------------------------
                                   parent                            sibling                                              
                                /         \                        /         \                                                 
                          sibling (B)     pNode (B)          nephew (B)       parent (B)                                      
                              /                                                 \                                                 
                          nephew (R)                                          pNode(B)                                                                        
                        ------------------------------------------------------------------------               
                     */                  
                    RBTreeRightRotate(pRBTree, parent);
                    nephew->color = NodeColor::BLACK;                    
                    sibling->color = parent->color;
                    parent->color = NodeColor::BLACK;                    
                } else {
                    /*
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (two rotation + recoloring)
                        ------------------------------------------------------------------------
                                   parent                            nephew                                              
                                /         \                        /         \                                                 
                          pNode (B)     sibling (B)           parent (B)     sibling (B)                                   
                                        /                       /                                                                 
                                     nephew (R)             pNode(B)                                                                        
                        ------------------------------------------------------------------------               
                     */                       
                    RBTreeRightRotate(pRBTree, sibling);
                    RBTreeLeftRotate(pRBTree, parent);
                    nephew->color = parent->color;
                    parent->color = NodeColor::BLACK;                    
                }
            } else {
                nephew = sibling->right;
                // the only red nephew is on the sibling's right
                if (RBTreeNodeIsOnLeft(sibling)) {
                    /*
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (two rotations + recoloring)
                        ------------------------------------------------------------------------
                                   parent                            nephew                                              
                                /         \                        /         \                                                 
                          sibling (B)    pNode (B)           sibling (B)     parent (B)                                   
                                \                                               \                                                 
                                nephew (R)                                     pNode (B)                                                             
                        ------------------------------------------------------------------------               
                     */                     
                    RBTreeLeftRotate(pRBTree, sibling);
                    RBTreeRightRotate(pRBTree, parent);
                    nephew->color = parent->color;
                    parent->color = NodeColor::BLACK;                    
                } else {
                    /*
                        ------------------------------------------------------------------------
                          Before fixing                 After fixing (one rotation + recoloring)
                        ------------------------------------------------------------------------
                                   parent                            sibling                                              
                                /         \                        /         \                                                 
                          pNode (B)     sibling (B)           parent (B)     nephew (B)                                   
                                            \                    /                                                                 
                                          nephew (R)          pNode(B)                                                                        
                        ------------------------------------------------------------------------               
                     */ 
                    RBTreeLeftRotate(pRBTree, parent);
                    nephew->color = NodeColor::BLACK;
                    sibling->color = parent->color;
                    parent->color = NodeColor::BLACK;                    
                }
            }
        } else { // no red nephew
            sibling->color = NodeColor::RED;
            if (parent->color == NodeColor::BLACK) {
                RBTreeFixDoubleBlack(pRBTree, parent);
            } else {
                // compensate the loss of black height in its children
                parent->color = NodeColor::BLACK;
            }
        }
    }
}

/*
    pNode is the node to be deleted.
 */
static void RBTreeDeleteNode(RBTree *pRBTree, RBTreeNode *pNode) {
    RBTreeNode *pReplacement = nullptr; 
    RBTreeNode *parent = pNode->parent;
    
    if (pNode->left == nullptr && pNode->right == nullptr) {  // pNode has no child
        if (pNode == pRBTree->root) {
            pRBTree->root = nullptr;
        } else {
            if (pNode->color == NodeColor::BLACK) { // Need to fix doubl black when deleting a black node
                RBTreeFixDoubleBlack(pRBTree, pNode);
            } 
            // deattach from its parent
            if (RBTreeNodeIsOnLeft(pNode)) {
                parent->left = nullptr;
            } else {
                parent->right = nullptr;
            }
        }
        delete pNode;
    } else if (pNode->left && pNode->right) { // pNode has two children
        /*
            pReplacment is pNode's in-order successor, the left-most node in pNode's right subtree.
            So, pReplacement has no more than one child.
            After swapping, a two-child problem is converted into one-child or zero-child problem.
         */    
        pReplacement = RBTreeNodeGetSuccessor(pNode->right);
        RBTreeNodeSwapKeys(pReplacement, pNode);
        assert(!(pReplacement->left && pReplacement->right));        
        RBTreeDeleteNode(pRBTree, pReplacement);
    } else { // pNode has only one child. 
        /*
            According to the red-black tree's properties, it means that
            
            1 pNode's color must be black.
            2 Its child's color must be NodeColor::RED when pNode has only one child.
            3 There are only two nodes in the subtree pointed to by pNode.
         */
        pReplacement = pNode->left ? pNode->left : pNode->right;
        assert(pNode->color == NodeColor::BLACK);
        assert(pReplacement->color == NodeColor::RED);

        if (pNode == pRBTree->root) {
            // After deletion, there will be only one node.
            pNode->k = pReplacement->k;
            pNode->left = nullptr;
            pNode->right = nullptr;
            delete pReplacement;            
        } else {
            /*
                pNode is not root. 
                So its parent is not nullptr. 
                Replace pNode with pReplacement
             */
            if (RBTreeNodeIsOnLeft(pNode)) {
                parent->left = pReplacement;
            } else {
                parent->right = pReplacement;
            }
            delete pNode;
            pReplacement->parent = parent;
            pReplacement->color = NodeColor::BLACK;
        }        
    }
}

static void RBTreeInorderTraverse(RBTree *pRBTree, RBTreeNode *pNode) {
    if (pNode) {
        RBTreeInorderTraverse(pRBTree, pNode->left);
        printf("%ld ", pNode->k);
        RBTreeInorderTraverse(pRBTree, pNode->right);
    }
}

/*
    If k is found
        return the node which contains k (e.g., see RBTreeDelete()). 
    else
        return the last node while traversing (e.g., see RBTreeInsert()).
 */
RBTreeNode *RBTreeSearch(RBTree *pRBTree, TreeNodeKeyTy k) {
    RBTreeNode *cur = pRBTree->root;
    while (cur) {
        if (k < cur->k) {
            if (cur->left) {
                cur = cur->left;
            } else {
                break;
            }
        } else if (k == cur->k) {
            break;
        } else {
            if (cur->right) {
                cur = cur->right;
            } else {
                break;
            }
        }
    }
    return cur;
}

void RBTreeInsert(RBTree *pRBTree, TreeNodeKeyTy k) {
    if (pRBTree->root == nullptr) {
        pRBTree->root = CreateRBTreeNode(k, NodeColor::BLACK);
    } else {
        RBTreeNode *pNode = RBTreeSearch(pRBTree, k);
        if (pNode->k == k) {
            return;
        }
        // create newNode and insert it into pNode
        RBTreeNode *newNode = CreateRBTreeNode(k, NodeColor::RED);
        newNode->parent = pNode;
        if (k < pNode->k) {
            pNode->left = newNode;
        } else {
            pNode->right = newNode;
        }
        // Fix violations
        RBTreeFixRedRed(pRBTree, newNode);
    }
}

void RBTreeDelete(RBTree *pRBTree, TreeNodeKeyTy k) {
    if (pRBTree->root == nullptr) {
        return;
    }

    RBTreeNode *pNode = RBTreeSearch(pRBTree, k);

    if (pNode->k != k) {
        return;
    }
    RBTreeDeleteNode(pRBTree, pNode);
}

void RBTreePrintInOrder(RBTree *pRBTree) {
    RBTreeInorderTraverse(pRBTree, pRBTree->root);
    printf("\n");
}

///////////////////////////////////////////// IsRBTree() //////////////////////////////////

long RBTreeBlackHeight(RBTreeNode *pNode) {
    if (pNode) {
        long leftLen = RBTreeBlackHeight(pNode->left);
        long rightLen = RBTreeBlackHeight(pNode->right);
        assert(leftLen == rightLen);
        if (pNode->color == NodeColor::BLACK) {
            return 1 + leftLen;
        } else {
            return leftLen;
        }
    } else {
        return 0;
    }
}

static bool CheckRBTree(RBTreeNode *pNode) {
    if (pNode) {
        // Property 2: a node is either NodeColor::BLACK or NodeColor::RED
        if (pNode->color != NodeColor::BLACK && pNode->color != NodeColor::RED) {
            return false;
        }

        if (pNode->color == NodeColor::RED) {
            // Property 3: a red node shouldn't have any red child.
            if (RBTreeNodeHasRedChild(pNode)) {
                return false;
            }
        }

        // Property 4: The left and right subtrees have the same black height.
        if (RBTreeBlackHeight(pNode->left) != RBTreeBlackHeight(pNode->right)) {
            return false;
        }

        // Property 5: All null nodes are black.  

        // Recursively check left and right subtrees
        if (!CheckRBTree(pNode->left)) {
            return false;
        }

        if (!CheckRBTree(pNode->right)) {
            return false;
        }
    }
    return true;
}

/*
    This function returns true when root is a legal RB tree.
    Otherwise, it returns false.

    This function can be improved by using a table black_height[].
 */
bool IsRBTree(RBTree *pRBTree) {
    RBTreeNode *root = pRBTree->root;
    if (root) {
        // Property 1: the root is black.
        if (root->color != NodeColor::BLACK) {
            return false;
        }
        // Check other properties
        return CheckRBTree(root);
    } else {
        return true;
    }
}

