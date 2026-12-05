#ifndef BI_TREE_HPP
#define BI_TREE_HPP

#include <memory>
#include <string>

// Max length of an identifier (e.g., the name for a tree node) 
constexpr int MAX_ID_LEN = 127;

// node value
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
    // left subtree (owned by this node)
    std::unique_ptr<BiTreeNode> leftChild;
    // right subtree (owned by this node)
    std::unique_ptr<BiTreeNode> rightChild;
    // the current state when this node is pushed on the data stack (in non-recursive traversals)
    NodeState state = NodeState::NS_FROM_UP;
    // whether this node has been visited
    bool visited = false;
};

// An owning pointer: the whole tree is released when the root is destroyed
using BiTreeNodePtr = std::unique_ptr<BiTreeNode>;

using NodeVisitor = void (*)(BiTreeNode *pNode);


void PreOrderTraversal(BiTreeNode *root, NodeVisitor visit);
void InOrderTraversal(BiTreeNode *root, NodeVisitor visit);
void PostOrderTraversal(BiTreeNode *root, NodeVisitor visit);



// If nodeName is nullptr, the string representation of numVal is used as its node name.
BiTreeNodePtr CreateBinaryTreeNode(long numVal, const char *nodeName, BiTreeNodePtr left, BiTreeNodePtr right);

//BiTreeNodePtr CreateBinaryTree();

void ReleaseBinaryTree(BiTreeNodePtr &root);

void BiTree2Dot(const BiTreeNode *root, 
               const std::string &filePath,
               const std::string &graphName,
               bool displayVisited);

// Based on Graph2Dot()
void GenOneImage(const BiTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo);

/////////////////////////////////// Binary Search Tree ///////////////////////////////////////////

// In C, the parameter is a pointer to a pointer (BiTreeNodePtr *p2NodePtr).
// In C++, it is a reference to the owning pointer (BiTreeNodePtr &nodePtr).
void BiTreeInsert(BiTreeNodePtr &nodePtr, long numVal, const char *nodeName);

BiTreeNodePtr BiTreeInsert2(BiTreeNodePtr pNode, long numVal, const char *nodeName);


BiTreeNode *BiTreeSearch(BiTreeNode *root, long numVal);


BiTreeNode *BiTreeMinValueNode(BiTreeNode *root);

//void BiTreeDelete(BiTreeNodePtr &nodePtr, long numVal);
void BiTreeDelete(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal);

BiTreeNodePtr BiTreeDelete2(BiTreeNodePtr pNode, long numVal);

#endif
