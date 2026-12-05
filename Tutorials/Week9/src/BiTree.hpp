#ifndef BI_TREE_HPP
#define BI_TREE_HPP

#include <functional>
#include <string>

// token value
struct NodeValue {
    // e.g, "9000", "Node A", "Node B"
    std::string name;
    // value of an integer, e.g., 2024
    long numVal = 0;
};


/*
    During the depth-first traversal of a binary tree,
    there are three times we arrive at a binary tree node:

    (1) from its parent
    (2) from its left child
    (3) from its right child

    We can use the following node states to represent different stages
    when we walk through a binary tree node in a non-recursive algorithm.


                 |
                 |  NS_FROM_UP
                 |
                 v
          ----------------
          |              |
          | BiTree Node  |
          ----------------
                ^  ^
               /    \
              /      \
             /        \
    NS_FROM_LEFT        NS_FROM_RIGHT

    It is a simple finite-state machine, with the following state transition:

     NS_FROM_UP  --->  NS_FROM_LEFT  ---> NS_FROM_RIGHT

    For more information about the finite-state machine (Finite Automata, including DFA/NFA),
    please refer to COMP9102 (Programming Languages and Compilers).

    For a non-recursive pre-order traversal,
      we need to visit the top node on the stack when it is at state NS_FROM_UP.
    For a non-recursive in-order traversal,
      we need to visit the top node on the stack when it is at state NS_FROM_LEFT.
    For a non-recursive post-order traversal,
      we need to visit the top node on the stack when it is at state NS_FROM_RIGHT.
 */

enum class NodeState {
    NS_FROM_UP,      // 0
    NS_FROM_LEFT,    // 1
    NS_FROM_RIGHT,   // 2
};


struct BiTreeNode {
    /*
     The value of a binary tree node:

     1. an integer for representing the node's value (e.g., 300),

     2. a string for representing its node name
     */
    NodeValue value;
    // left subtree
    BiTreeNode *leftChild = nullptr;
    // right subtree
    BiTreeNode *rightChild = nullptr;
    // the current state when this node is pushed on the data stack (in non-recursive traversals)
    NodeState state = NodeState::NS_FROM_UP;
    // whether this node has been visited
    bool visited = false;
};

// A tree node is owned by its parent (the root is owned by the caller);
// the whole tree is freed by ReleaseBinaryTree().
using BiTreeNodePtr = BiTreeNode *;

// Any callable (function, lambda, ...) taking a node
using NodeVisitor = std::function<void(BiTreeNodePtr pNode)>;

void PreOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit);
void InOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit);
void PostOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit);



BiTreeNodePtr CreateBinaryTreeNode(long numVal, const char *nodeName, BiTreeNodePtr left, BiTreeNodePtr right);

//BiTreeNodePtr CreateBinaryTree();

void ReleaseBinaryTree(BiTreeNodePtr root);

void BiTree2Dot(BiTreeNodePtr root,
                const std::string &filePath,
                const std::string &graphName,
                bool displayVisited);

// Based on Graph2Dot()
void GenOneImage(BiTreeNodePtr root, const std::string &graphName, const std::string &fileName, long seqNo);

/////////////////////////////////// Binary Search Tree ///////////////////////////////////////////

// nodePtr is a reference to the pointer (the root, or a leftChild/rightChild field) to be updated.
// (In C, it was a pointer to pointer: BiTreeNodePtr *p2NodePtr)
void BiTreeInsert(BiTreeNodePtr &nodePtr, long numVal, const char *nodeName);


BiTreeNodePtr BiTreeSearch(BiTreeNodePtr root, long numVal);


BiTreeNodePtr BiTreeMinValueNode(BiTreeNodePtr root);

//void BiTreeDelete(BiTreeNodePtr &nodePtr, long numVal);
void BiTreeDelete(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal);

#endif
