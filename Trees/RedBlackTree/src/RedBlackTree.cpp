#include <cassert>  // assert()
#include <cstdio>   // printf() and snprintf()
#include <string>
#include "RedBlackTree.hpp"
#include "RBTree2Dot.hpp"
#include "Queue.hpp"

// 
enum DoubleBlackState {
    // no violation in deletion or fixed
    NO_DOUBLE_BACK = 0,
    // violation in deletion generated
    DOUBLE_BLACK_GENERATED = 1,
    // violation in deletion propagated from its left child
    DOUBLE_BLACK_FROM_LEFT = 2,
    // violation in deletion propagated from its right child
    DOUBLE_BLACK_FROM_RIGHT = 3,
};

enum TraversalDirection {
    // the node being visited is a left node
    TURN_LEFT = 2,
    // the node being visited is a right node
    TURN_RIGHT = 3
};

// whether to generate intermediate images in inserting or deleting nodes
static constexpr bool ENABLE_GEN_INTERMEDIATE_IMAGES = true;

static bool hasIntermediateImages = false;

/*
    In C, this was the macro GenOneImage(root, cnt, graphName, fileName, comment, nodeKey), which implicitly used
    the variables root, cnt, graphName and fileName in the caller.
    In C++, we use an inline function and pass them explicitly.
 */
static inline void GenOneImage(RBTreeNodePtr root, long &cnt, const char *graphName, const char *fileName,
                               const char *comment, long nodeKey) {
    if constexpr (ENABLE_GEN_INTERMEDIATE_IMAGES) {
        if (hasIntermediateImages) {
            cnt++;
            RBTreeGenOneImage(root, graphName, fileName, cnt, comment, nodeKey);
        }
    }
}

static constexpr int ILLEGAL_TREE_HEIGHT = -1;

/*
    The cases in FixViolationsInInsertion():

    e.g., RedParentRedUncle_RXXX represents

                Grandparent
                 /     \
                /       \
        Red Parent     Red Uncle
            /
           /
        Red Child (inserted)
 */
enum RBTreeNodeState {
    // R + R
    RedParentRedUncle_RXXX, // red parent, red uncle, left red child
    RedParentRedUncle_XRXX, // red parent, red uncle, right red child
    RedUncleRedParent_XXRX, // red uncle, red parent, left red child
    RedUncleRedParent_XXXR, // red uncle, red parent, right red child
    // R + B
    RedParentBlackUncle_RXXX, // red parent, black uncle, left red child
    RedParentBlackUncle_XRXX, // red parent, black uncle, right red child
    BlackUncleRedParent_XXRX, // black uncle, red parent, left red child
    BlackUncleRedParent_XXXR, // black uncle, red parent, right red child
    // other: e.g., B + B
    OtherRBState,
};

static bool FixBlackRightSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                           const char *graphName, const char *fileName, long &cnt);

static bool FixBlackLeftSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                           const char *graphName, const char *fileName, long &cnt);                                          

void SetIntermediateImages(bool enableState) {
    hasIntermediateImages = enableState;
}

static void SetTreeNodeColor(RBTreeNodePtr pNode, NodeColor color) {
    pNode->color = color;
}

bool hasRedLeft(RBTreeNodePtr pNode) {
    return pNode->left && pNode->left->color == NodeColor::RED;
}

bool hasBlackLeft(RBTreeNodePtr pNode) {
    return (!pNode->left) || (pNode->left->color == NodeColor::BLACK);
}

bool hasRedRight(RBTreeNodePtr pNode) {
    return pNode->right && pNode->right->color == NodeColor::RED;
}

bool hasBlackRight(RBTreeNodePtr pNode) {
    return (!pNode->right) || (pNode->right->color == NodeColor::BLACK);
}

static RBTreeNodeState GetRBTreeNodeState(RBTreeNodePtr pNode) {
    assert(pNode);

    if (hasRedLeft(pNode) && hasRedRight(pNode)) {
        if (hasRedLeft(pNode->left)) {
            return RedParentRedUncle_RXXX;
        } else if (hasRedRight(pNode->left)) {
            return RedParentRedUncle_XRXX;
        } else if (hasRedLeft(pNode->right)) {
            return RedUncleRedParent_XXRX;
        } else if (hasRedRight(pNode->right)) {
            return RedUncleRedParent_XXXR;
        }
    } else if (hasRedLeft(pNode) && hasBlackRight(pNode)) {
        if (hasRedLeft(pNode->left)) {
            return RedParentBlackUncle_RXXX;
        } else if (hasRedRight(pNode->left)) {
            return RedParentBlackUncle_XRXX;
        }
    } else if (hasBlackLeft(pNode) && hasRedRight(pNode)) {
        if (hasRedLeft(pNode->right)) {
            return BlackUncleRedParent_XXRX;
        } else if (hasRedRight(pNode->right)) {
            return BlackUncleRedParent_XXXR;
        }
    }
    return OtherRBState;
}

/////////////////////////////////// Red-Black Tree ///////////////////////////////////////////

void RBTreeResetBlackHeight(RBTreeNode *pNode) {
    if (pNode) {
        pNode->blackHeight = ILLEGAL_TREE_HEIGHT;
        RBTreeResetBlackHeight(pNode->left);
        RBTreeResetBlackHeight(pNode->right);
    }
}

long RBTreeBlackHeight(RBTreeNode *pNode) {
    if (pNode) {
        if (pNode->blackHeight != ILLEGAL_TREE_HEIGHT) {
            return pNode->blackHeight;
        }        
        long leftLen = RBTreeBlackHeight(pNode->left);
        long rightLen = RBTreeBlackHeight(pNode->right);
        assert(leftLen == rightLen);
        if (pNode->color == NodeColor::BLACK) {
            pNode->blackHeight = 1 + leftLen;
            return 1 + leftLen;
        } else {
            pNode->blackHeight = leftLen;
            return leftLen;
        }
    } else {
        return 0;
    }
}

// Ignore node color
long RBTreeGetRealHeight(RBTreeNode *pNode) {
    if (pNode) {
        long leftLen = RBTreeGetRealHeight(pNode->left);
        long rightLen = RBTreeGetRealHeight(pNode->right);
        return leftLen > rightLen ? (leftLen + 1) : (rightLen + 1);     
    } else {
        return 0;
    }
}

static RBTreeNodePtr CreateRBTreeNode(long numVal, const char *nodeName, RBTreeNodePtr left, RBTreeNodePtr right) {
    (void) nodeName;
    // value-initialization: all fields are zero-initialized (like memset() in C)
    RBTreeNodePtr pNode = new RBTreeNode{};
    pNode->value.numVal = numVal;
    pNode->left = left;
    pNode->right = right;
    pNode->visited = false;
    pNode->blackHeight = ILLEGAL_TREE_HEIGHT;
    SetTreeNodeColor(pNode, NodeColor::RED);
    return pNode;
}

RBTreeNodePtr CreateRBTree() {
    return nullptr;
}

void ReleaseRBTree(RBTreeNodePtr root) {
    if (root) {
        ReleaseRBTree(root->left);
        ReleaseRBTree(root->right);
        delete root;
    }
}

void InOrderTraversal(RBTreeNodePtr root, NodeVisitor visit) {
    if (root) {
        InOrderTraversal(root->left, visit);
        visit(root);
        InOrderTraversal(root->right, visit);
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
     Node0   NodeB (or nullptr)                            NodeB (or nullptr)
    ------------------------------------------------------------------------
 */
static void RBTreeRightRotate(RBTreeNodePtr &nodePtr) {
    RBTreeNodePtr pNodeC = nodePtr;
    RBTreeNodePtr pNodeA = pNodeC->left;
    RBTreeNodePtr pNodeB = pNodeA->right;

    pNodeA->right = pNodeC;
    pNodeC->left = pNodeB;
    nodePtr = pNodeA;
}

/*
    -----------------------------------------------------------------------
      Before rotation                After left rotation
    -----------------------------------------------------------------------
           nodePtr                       nodePtr 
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
static void RBTreeLeftRotate(RBTreeNodePtr &nodePtr) {
    RBTreeNodePtr pNodeA = nodePtr;
    RBTreeNodePtr pNodeC = pNodeA->right;
    RBTreeNodePtr pNodeB = pNodeC->left;

    pNodeC->left = pNodeA;
    pNodeA->right = pNodeB;
    nodePtr = pNodeC;
}

//////////////////////////////////////////  RBTreeInsert() //////////////////////////////////////////////

/*
    The unbalance might be propagated upward.
 */
static void FixViolationsInInsertion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                     long &cnt, const char *graphName, const char *fileName) {
    RBTreeNodePtr pNode = nodePtr;
    assert(pNode);

    RBTreeNodeState state = GetRBTreeNodeState(pNode);
    if (state == OtherRBState) {
        return;
    }
    //GenOneImage(root, cnt, graphName, fileName, "Before FixViolationsInInsertion()", nodePtr->value.numVal);
    switch (state){
    case RedParentRedUncle_RXXX:
    case RedParentRedUncle_XRXX:
    case RedUncleRedParent_XXRX:
    case RedUncleRedParent_XXXR:
        GenOneImage(root, cnt, graphName, fileName, "red uncle + black grandparent:\n"
                    "after coloring, propagate it upwards to", 
                    pNode->value.numVal);    
        /*
            RedParentRedUncle_RXXX:
            (Other three cases omitted)

            -----------------------------------------------------------------------
                    Initial                        After recoloring
            -----------------------------------------------------------------------

                   nodePtr                             nodePtr  
                     |                                   |
                     |                                   |
                     V                                   V
                    Node (B)                         Node (R)
                  /      \                            /      \
                 /        \                          /        \
             Red Parent    Red Uncle         Red Parent (B)    Red Uncle (B)
               /                                   /
              /                                   /
            Red Child (inserted)            Red Child

            -----------------------------------------------------------------------
         */
        SetTreeNodeColor(pNode, NodeColor::RED);
        SetTreeNodeColor(pNode->left, NodeColor::BLACK);
        SetTreeNodeColor(pNode->right, NodeColor::BLACK);

        break;
    case RedParentBlackUncle_RXXX:
        GenOneImage(root, cnt, graphName, fileName, "black right uncle + black grandparent:\n"
                    "right rotation and coloring, to fix the red-red violation at the RXXX grandchild of", 
                    pNode->value.numVal);      
        /*
            -----------------------------------------------------------------------
                  Initial                   After right rotation and recoloring
            -----------------------------------------------------------------------

                   nodePtr                             nodePtr  
                     |                                   |
                     |                                   |
                     V                                   V
                   Node (B)                          Red Parent (B)
                  /      \                            /      \
                 /        \                          /        \
            Red Parent   Black Uncle         Red Child      Node (R)
               /         (null)                                  \
              /                                                   \
            Red Child                                        Black Uncle (null)
            (inserted)
            -----------------------------------------------------------------------
         */
        RBTreeRightRotate(nodePtr);

        SetTreeNodeColor(nodePtr, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr->right, NodeColor::RED);

        break;
    case RedParentBlackUncle_XRXX:
        GenOneImage(root, cnt, graphName, fileName, "black right uncle + black grandparent:\n"
                    "LR rotations and coloring, to fix the red-red violation at the XRXX grandchild of", 
                    pNode->value.numVal);      
        /*  

            ------------------------------------------------------------------------------------------------------
                  Initial                      After left rotation         After right rotation and recoloring
            ------------------------------------------------------------------------------------------------------

                   nodePtr                            nodePtr                          nodePtr  
                     |                                  |                                |
                     |                                  |                                |
                     V                                  V                                V
                   Node (B)                           Node (B)                       Red Child (B)
                  /      \                           /      \                         /      \
                 /        \                         /        \                       /        \
            Red Parent   Black Uncle           Red Child   Black Uncle      Red Parent      Node (R)
                 \       (null)                   /         (null)                               \
                  \                              /                                                \
                  Red Child                 Red Parent                                     Black Uncle (null)
                  (inserted)
            ------------------------------------------------------------------------------------------------------
         */
        RBTreeLeftRotate(pNode->left);
        GenOneImage(root, cnt, graphName, fileName, "After left rotation", pNode->left->value.numVal);

        RBTreeRightRotate(nodePtr);

        SetTreeNodeColor(nodePtr, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr->right, NodeColor::RED);

        break;
    case BlackUncleRedParent_XXRX:
        GenOneImage(root, cnt, graphName, fileName, "black left uncle + black grandparent:\n"
                    "RL rotations and coloring, to fix the red-red violation at the XXRX grandchild of", 
                    pNode->value.numVal);      
        /*
            ------------------------------------------------------------------------------------------------------
                  Initial                       After right rotation          After left rotation and recoloring
            ------------------------------------------------------------------------------------------------------

                   nodePtr                            nodePtr                          nodePtr  
                     |                                  |                                |
                     |                                  |                                |
                     V                                  V                                V
                    Node (B)                           Node (B)                        Red Child (B)
                  /      \                           /      \                          /      \
                 /        \                         /        \                        /        \
            Black Uncle   Red Parent           Black Uncle   Red Child             Node (R)    Red Parent
             (null)       /                      (null)        \                    /
                         /                                      \                  /
                     Red Child                                Red Parent      Black Uncle
                     (inserted)                                                  (null)
            ------------------------------------------------------------------------------------------------------
         */
        RBTreeRightRotate(pNode->right);
        GenOneImage(root, cnt, graphName, fileName, "After right rotation", pNode->right->value.numVal);

        RBTreeLeftRotate(nodePtr);

        SetTreeNodeColor(nodePtr, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr->left, NodeColor::RED);

        break;
    case BlackUncleRedParent_XXXR:
        GenOneImage(root, cnt, graphName, fileName, "black left uncle + black grandparent:\n"
                    "left rotation and coloring, to fix the red-red violation at the XXXR grandchild of", 
                    pNode->value.numVal);      
        /*
            -----------------------------------------------------------------------
                  Initial                    After left rotation and recoloring
            -----------------------------------------------------------------------

                   nodePtr                             nodePtr  
                     |                                   |
                     |                                   |
                     V                                   V
                   Node (B)                          Red Parent (B)
                  /      \                            /      \
                 /        \                          /        \
            Black Uncle   Red Parent           Node (R)      Red Child
              (null)         \                      /
                              \                    /
                           Red Child         Black Uncle (null)
                           (inserted)
            -----------------------------------------------------------------------
         */
        RBTreeLeftRotate(nodePtr);

        SetTreeNodeColor(nodePtr, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr->left, NodeColor::RED);

        break;
    default:
        break;
    }
    GenOneImage(root, cnt, graphName, fileName, "After fixing the red-red violation at the grandchild of", (pNode)->value.numVal);
}

static void RecursiveRBTreeInsert(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, long numVal, const char *nodeName, long &cnt) {
    RBTreeNodePtr pNode = nodePtr;

    const char *graphName = "RBTree";
    const char *fileName = "images/RBTree1Insert";

    if (pNode == nullptr) {
        RBTreeNodePtr tmp = CreateRBTreeNode(numVal, nodeName, nullptr, nullptr);
        nodePtr = tmp;
        // printf("inserting %ld\n", numVal);
        return;
    } else {
        // on stack
        pNode->visited = true;
        if (numVal < pNode->value.numVal) {
            RecursiveRBTreeInsert(root, pNode->left, numVal, nodeName, cnt);
        } else if (numVal > pNode->value.numVal) {
            RecursiveRBTreeInsert(root, pNode->right, numVal, nodeName, cnt);
        } else {
            // If numVal is already in the binary search tree, do nothing.
            // off stack
            pNode->visited = false;
            return;
        }
        // The inserted node is RED node. We will update black heights in FixViolationsInInsertion().        
        FixViolationsInInsertion(root, nodePtr, cnt, graphName, fileName);
        // off stack
        pNode->visited = false;
    }
}

void RBTreeInsert(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, long numVal, const char *nodeName, long &cnt) {
    RecursiveRBTreeInsert(root, nodePtr, numVal, nodeName, cnt);
    RBTreeNodePtr pNode = nodePtr;
    pNode->color = NodeColor::BLACK;
}

//////////////////////////////////////////  RBTreeDelete() //////////////////////////////////////////////

static RBTreeNodePtr BiTreeMaxValueNode(RBTreeNodePtr root) {
    RBTreeNodePtr cur = root;
    // Get the right-most node
    while ((cur != nullptr) && (cur->right != nullptr)) {
        cur = cur->right;
    }
    return cur;
}

/*
    The unbalance can be fixed in this function.
 */
static bool FixRedRightSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                         const char *graphName, const char *fileName, long &cnt) {
    RBTreeNodePtr pNode = nodePtr;
    GenOneImage(root, cnt, graphName, fileName, "red right sibling + black parent:\n"
                  "left rotation and coloring, to convert it into a black-sibling-red-parent violation", 
                  pNode->value.numVal);    
    // sibling will become a black grandparent
    SetTreeNodeColor(pNode->right, NodeColor::BLACK);
    SetTreeNodeColor(pNode, NodeColor::RED);
    /*

        -----------------------------------------------------------------------
                  Initial                      After left rotation + coloring
        -----------------------------------------------------------------------

                    nodePtr                                  nodePtr  
                      |                                        |
                      |                                        |
                      V                                        V
                  Node (B)                                Sibling (B)
                  /      \                                 /        \
                 /        \                               /          \
        Deleted (B)     Sibling (R)                  Node (R)      Black2
                         /      \                    /     \
                        /        \                  /       \
                    Black1       Black2       Deleted (B)    Black1

        =======================================================================
        Black1 and Black2 may have 0, 1, or 2 red children.

        The red-black tree needs to be rebalanced later.
        -----------------------------------------------------------------------
     */
    RBTreeLeftRotate(nodePtr);
    GenOneImage(root, cnt, graphName, fileName, "After left rotation and coloring,\n"
                  "a black-sibling-red-parent violation at the left child of", 
                  pNode->value.numVal);

    return FixBlackRightSiblingInDeletion(root, nodePtr->left, graphName, fileName, cnt);  
}

/*
    The unbalance can be fixed in this function.
 */
static bool FixRedLeftSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                        const char *graphName, const char *fileName, long &cnt) {
    RBTreeNodePtr pNode = nodePtr;
    GenOneImage(root, cnt, graphName, fileName, "red left sibling + black parent:\n"
                  "right rotation and coloring, to convert it into a black-sibling-red-parent violation", 
                  pNode->value.numVal);      
    // sibling will become a black grandparent
    SetTreeNodeColor(pNode->left, NodeColor::BLACK);
    SetTreeNodeColor(pNode, NodeColor::RED);  
    /*
        -----------------------------------------------------------------------
                     Initial               After right rotation and recoloring
        -----------------------------------------------------------------------

                       nodePtr                             nodePtr  
                         |                                   |
                         |                                   |
                         V                                   V
                      Node (B)                           Sibling (B)
                      /      \                           /     \
                     /        \                         /       \
             Sibling (R)     Deleted (B)             Black1    Node (R)
                /      \                                       /   \
               /        \                                     /     \
           Black1       Black2                            Black2     Deleted (B)

        =======================================================================
        Black1 and Black2 may have 0, 1, or 2 red children.

        The red-black tree needs to be rebalanced later.
    -----------------------------------------------------------------------
     */
    RBTreeRightRotate(nodePtr);
    GenOneImage(root, cnt, graphName, fileName, "After right rotation and coloring,\n"
                  "a black-sibling-red-parent violation at the right child of", 
                  pNode->value.numVal);
    return FixBlackLeftSiblingInDeletion(root, nodePtr->right, graphName, fileName, cnt);  
}

/*
    The unbalance might be propagated upward.
 */
static bool FixBlackRightSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                           const char *graphName, const char *fileName, long &cnt) {
    RBTreeNodePtr pNode = nodePtr;

    if (hasBlackLeft(pNode->right) && hasBlackRight(pNode->right)) {
        if (pNode->color == NodeColor::RED) {
            GenOneImage(root, cnt, graphName, fileName, "black right sibling + two black nephews + red parent:\n"
                          "coloring, to fix double black at the left child of ", pNode->value.numVal);
        } else {
            GenOneImage(root, cnt, graphName, fileName, "black right sibling + two black nephews + black parent:\n"
                          "after coloring, propagate the double black upwards from the left child of", pNode->value.numVal);
        }
        /*
            Case 1:  black right sibling + two black nephews

            -----------------------------------------------------------------------
                    Initial                         After recoloring
            -----------------------------------------------------------------------

                     nodePtr                           nodePtr  
                       |                                 |
                       |                                 |
                       v                                 v
                      Node                             Node (B)
                    /      \                          /      \
                   /        \                        /        \
            Deleted (B)    Sibling (B)        Deleted (B)    Sibling (R)
                            /  \                              /  \
                           /    \                            /    \
                         null    null                      null    null
            -----------------------------------------------------------------------

            We propagate the 'double black' (i.e., Deleted (B)) upwards if 'Node' was BLACK before recoloring.
            But if 'Node' was RED, then the red-black tree is balanced after recoloring.
         */
        bool fixed = false;
        if (pNode->color == NodeColor::RED) {
            fixed = true;
        }
        SetTreeNodeColor(pNode->right, NodeColor::RED);
        SetTreeNodeColor(pNode, NodeColor::BLACK);

        return fixed;
    } else if (hasRedRight(pNode->right)) {
        GenOneImage(root, cnt, graphName, fileName, "black right sibling + red right nephew:\n"
                      "left rotation and coloring, to fix the double black at the left child of", pNode->value.numVal);
        NodeColor rootColor = pNode->color;
        /*
            Case 2: black right sibling + red right nephew (Red2)

            -----------------------------------------------------------------------
                     Initial                After left rotation and recoloring
            -----------------------------------------------------------------------

                     nodePtr                           nodePtr  
                       |                                 |
                       |                                 |
                       v                                 v
                    Node (rootColor)                   Sibling (rootColor)
                    /      \                          /      \
                   /        \                        /        \
            Deleted (B)    Sibling (B)           Node (B)    Red2 (B)
                               \                   /
                                \                 /
                                Red2           Deleted (B)
            -----------------------------------------------------------------------
         */
        RBTreeLeftRotate(nodePtr);

        SetTreeNodeColor(pNode, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr->right, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr, rootColor);

    } else if (hasRedLeft(pNode->right)) {
        GenOneImage(root, cnt, graphName, fileName, "black right sibling + red left nephew:\n"
                      "RL rotations and coloring, to fix the double black at the left child of", pNode->value.numVal);
        NodeColor rootColor = pNode->color;
        /*
            Case 3: black right sibling + red left nephew (Red1), but no red right nephew (Red2)

            ---------------------------------------------------------------------------------------------------------------
                     Initial                     After right rotation              After left rotation and  recoloring
            ---------------------------------------------------------------------------------------------------------------

                     nodePtr                           nodePtr                              nodePtr  
                       |                                 |                                    |
                       |                                 |                                    |
                       v                                 v                                    v
                    Node (rootColor)                   Node (rootColor)                     Red1 (rootColor)
                    /      \                          /      \                             /      \
                   /        \                        /        \                           /        \
            Deleted (B)    Sibling (B)         Deleted (B)    Red1                  Node (B)    Sibling (B)
                            /  \                                 \                      /
                           /    \                                 \                    /
                         Red1   null                             Sibling (B)      Deleted (B)
            ---------------------------------------------------------------------------------------------------------------
         */
        RBTreeRightRotate(nodePtr->right);

        GenOneImage(root, cnt, graphName, fileName, "After right rotation", nodePtr->right->value.numVal);

        RBTreeLeftRotate(nodePtr);

        SetTreeNodeColor(pNode, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr, rootColor);
   
    }
    return true;
}

/*
    The unbalance might be propagated upward.
 */
static bool FixBlackLeftSiblingInDeletion(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                          const char *graphName, const char *fileName, long &cnt) {
    RBTreeNodePtr pNode = nodePtr;
    NodeColor rootColor = pNode->color;
    if (hasBlackLeft(pNode->left) && hasBlackRight(pNode->left)) {
        if (pNode->color == NodeColor::RED) {
            GenOneImage(root, cnt, graphName, fileName, "black left sibling + two black nephews + red parent:\n "
                          "coloring, to fix the double black at the right child of", pNode->value.numVal);
        } else {
            GenOneImage(root, cnt, graphName, fileName, "black left sibling + two black nephews + black parent:\n"
                          "after coloring, propagate the double black upwards from the right child of", pNode->value.numVal);
        }        
        /*
            Case 1:  black left sibling + two black nephews

            -----------------------------------------------------------------------
                      Initial                        After recoloring
            -----------------------------------------------------------------------

                     nodePtr                             nodePtr  
                       |                                   |
                       |                                   |
                       v                                   v
                      Node                                Node (B)
                    /      \                            /      \
                   /        \                          /        \
            Sibling (B)    Deleted (B)          Sibling (R)    Deleted (B)
                /  \                                /  \
               /    \                              /    \
             null    null                        null    null
            -----------------------------------------------------------------------

            We propagate the 'double black' (i.e., Deleted (B)) upwards if 'Node' was BLACK before recoloring.
            But if 'Node' was RED, then the red-black tree is balanced after recoloring.
         */
        bool fixed = false;
        if (pNode->color == NodeColor::RED) {
            fixed = true;
        }
        SetTreeNodeColor(pNode->left, NodeColor::RED);
        SetTreeNodeColor(pNode, NodeColor::BLACK);
        return fixed;
    } else if (hasRedRight(pNode->left)) {
        GenOneImage(root, cnt, graphName, fileName, "black left sibling + red right nephew:\n"
                      "LR rotations and coloring, to fix the double black at the right child of", pNode->value.numVal);
        /*
            Case 2: black left sibling + red right nephew (Red2)

            ---------------------------------------------------------------------------------------------------------------
                      Initial                       After left rotation              After right rotation and  recoloring
            ---------------------------------------------------------------------------------------------------------------

                     nodePtr                            nodePtr                          nodePtr  
                       |                                  |                                |
                       |                                  |                                |
                       v                                  v                                v
                  Node (rootColor)                    Node (rootColor)                   Red2 (rootColor)
                    /      \                           /      \                         /      \
                   /        \                         /        \                       /        \
            Sibling (B)    Deleted (B)             Red2       Deleted (B)        Sibling (B)    Node (B)
                /  \                               /                                               \
               /    \                             /                                                 \
                    Red2                   Sibling (B)                                              Deleted (B)
            ---------------------------------------------------------------------------------------------------------------
         */
        RBTreeLeftRotate(nodePtr->left);
        GenOneImage(root, cnt, graphName, fileName, "After left rotation", nodePtr->left->value.numVal);

        RBTreeRightRotate(nodePtr);

        SetTreeNodeColor(pNode, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr, rootColor);

    } else if (hasRedLeft(pNode->left)) {
        GenOneImage(root, cnt, graphName, fileName, "black left sibling + red left nephew:\n"
                      "right rotation and coloring, to fix the double black at the right child of", pNode->value.numVal);
        /*
            Case 3: black left sibling + red left nephew (Red1), but no red right nephew (Red2)

            -----------------------------------------------------------------------
                      Initial                 After right rotation and recoloring
            -----------------------------------------------------------------------

                     nodePtr                             nodePtr  
                       |                                   |
                       |                                   |
                       v                                   v
                     Node (rootColor)                  Sibling (rootColor)
                    /      \                            /      \
                   /        \                          /        \
            Sibling (B)    Deleted (B)            Red1 (B)    Node (B)
                /  \                                              \
               /    \                                              \
            Red1    null                                          Deleted (B)
            -----------------------------------------------------------------------
         */
        RBTreeRightRotate(nodePtr);

        SetTreeNodeColor(nodePtr->left, NodeColor::BLACK);
        SetTreeNodeColor(pNode, NodeColor::BLACK);
        SetTreeNodeColor(nodePtr, rootColor);

    }
    return true;
}

// The parameter root is only used for generating the image of the binary search tree.
// In this recursive function, nodePtr might refer to a sub-tree in the BST.
static DoubleBlackState RecursiveRBTreeDelete(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, 
                                              long numVal, long &cnt, TraversalDirection direction) {
    // static long cnt = 0;
    const char *graphName = "RBTree";
    const char *fileName = "images/RBTree2Delete";
    RBTreeNodePtr pNode = nodePtr;

    DoubleBlackState dbState = NO_DOUBLE_BACK;
    
    if (pNode) {
        // It is on stack
        pNode->visited = true;

        if (numVal < pNode->value.numVal) {
            dbState = RecursiveRBTreeDelete(root, pNode->left, numVal, cnt, TURN_LEFT);
        } else if (numVal > pNode->value.numVal) {
            dbState = RecursiveRBTreeDelete(root, pNode->right, numVal, cnt, TURN_RIGHT);
        } else {
            if (pNode->left == nullptr && pNode->right == nullptr) {   //// case 00: no child
                if (pNode->color == NodeColor::BLACK) {
                    if (direction == TURN_LEFT) {
                        dbState = DOUBLE_BLACK_FROM_LEFT;
                    } else {
                        dbState = DOUBLE_BLACK_FROM_RIGHT;
                    }
                }
                delete pNode;
                nodePtr = nullptr;
                GenOneImage(root, cnt, graphName, fileName, "After deleting", numVal);   
                return dbState;  
            } else if (pNode->left == nullptr && pNode->right != nullptr) { // case 01: only right  
                RBTreeNodePtr tmp = pNode->right;
                assert(pNode->color == NodeColor::BLACK && pNode->right->color == NodeColor::RED);
                pNode->right->color = NodeColor::BLACK;
                delete pNode;
                nodePtr = tmp; 
                pNode = tmp;               
            } else if (pNode->left != nullptr && pNode->right == nullptr) { // case 10: only left
                // case 10
                RBTreeNodePtr tmp = pNode->left;
                assert(pNode->color == NodeColor::BLACK && pNode->left->color == NodeColor::RED);
                pNode->left->color = NodeColor::BLACK;
                delete pNode;
                nodePtr = tmp;
                pNode = tmp;
            } else { // case 11:  with two children                
                // Get pNode's in-order pPredecessor, which is right-most node in its left sub-tree.
                RBTreeNodePtr pPredecessor = BiTreeMaxValueNode(pNode->left);

                // (Swapping is done for clearer debugging output)
                // Swap the values of the node pointed to by pNode and its in-order predecessor
                NodeValue val = pNode->value;
                // Copy the predecessor's value (this copy is necessary)
                pNode->value = pPredecessor->value;
                pPredecessor->value = val;

                GenOneImage(root, cnt, graphName, fileName, "After swapping, recursively delete", pPredecessor->value.numVal);

                // Now, numVal is in left sub-tree. Let us recursively delete it.
                // Temporarily, the whole binary search tree is at an inconsistent state.
                // It will become consistent when the deletion is really done.
                dbState = RecursiveRBTreeDelete(root, pNode->left, pPredecessor->value.numVal, cnt, TURN_LEFT);
            }
        }
        assert(pNode);
        // The deleted node has been replaced with a non-null node. 
        // If no double black or already fixed in lower tree nodes, return NO_DOUBLE_BACK
        if (dbState == NO_DOUBLE_BACK) {
            pNode->visited = false;
            return NO_DOUBLE_BACK;            
        } 
        // Try to fix the double black propagated from downwards
        bool fixed = false;
        if (dbState == DOUBLE_BLACK_FROM_LEFT) { // from its left child
            /*
                        nodePtr  
                          |
                          |
                          v
                         Node
                        /      \
                       /        \
                Deleted (B)    Sibling (R or B)
             */            
            if (hasRedRight(pNode)) {
                fixed = FixRedRightSiblingInDeletion(root, nodePtr, graphName, fileName, cnt);
            } else if (hasBlackRight(pNode) && pNode->right) {
                fixed = FixBlackRightSiblingInDeletion(root, nodePtr, graphName, fileName, cnt);
            } 
        } else if (dbState == DOUBLE_BLACK_FROM_RIGHT) { // from its right child
            /*
                            nodePtr  
                              |
                              |
                              v
                             Node
                            /      \
                           /        \
                Sibling (R or B)    Deleted (B)
             */            
            if (hasRedLeft(pNode)) {
                fixed = FixRedLeftSiblingInDeletion(root, nodePtr, graphName, fileName, cnt);
            } else if (hasBlackLeft(pNode) && pNode->left) {
                fixed = FixBlackLeftSiblingInDeletion(root, nodePtr, graphName, fileName, cnt);
            }            
        } 
        // If fixed, reset the state to be NO_DOUBLE_BACK
        if (fixed) {
            dbState = NO_DOUBLE_BACK;
        }
        // For algorithm visualization
        if (dbState != NO_DOUBLE_BACK) {
            // double black's view point
            GenOneImage(root, cnt, graphName, fileName, "Propagate the double black upwards to", pNode->value.numVal);
        } else {
            GenOneImage(root, cnt, graphName, fileName, "After fixing the double black at the child of ", pNode->value.numVal);
        }
        // The violation cannot be fixed, propagate it upwards.
        if (!fixed) {
            if (direction == TURN_LEFT) {
                dbState = DOUBLE_BLACK_FROM_LEFT;
            } else {
                dbState = DOUBLE_BLACK_FROM_RIGHT;
            }
        }     
        // It is not on stack
        pNode->visited = false;        
    }
    return dbState;     
}

void RBTreeDelete(RBTreeNodePtr &root, RBTreeNodePtr &nodePtr, long numVal, long &cnt) {
    RecursiveRBTreeDelete(root, nodePtr, numVal, cnt, TURN_LEFT);
    RBTreeNodePtr pNode = nodePtr;
    if (pNode) {
        pNode->color = NodeColor::BLACK;
    }
}

//////////////////////////////////////////  IsRBTree() //////////////////////////////////////////////

static bool CheckRBTree(RBTreeNodePtr pNode) {
    if (pNode) {
        // Property 2: a node is either BLACK or RED
        if (pNode->color != NodeColor::BLACK && pNode->color != NodeColor::RED) {
            return false;
        }

        if (pNode->color == NodeColor::RED) {
            // Property 3: a red node shouldn't have any red child.
            if (hasRedLeft(pNode) || hasRedRight(pNode)) {
                return false;
            }
        }

        // Property 4: The left and right subtrees have the same black height.
        if (RBTreeBlackHeight(pNode->left) != RBTreeBlackHeight(pNode->right)) {
            return false;
        }

        // Property 5: All null nodes are black.  See hasBlackLeft() and hasBlackRight()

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
 */
bool IsRBTree(RBTreeNodePtr root) {
    if (root) {
        // Property 1: the root is black.
        if (root->color != NodeColor::BLACK) {
            return false;
        }
        RBTreeResetBlackHeight(root);
        // Check other properties
        return CheckRBTree(root);
    } else {
        return true;
    }
}

