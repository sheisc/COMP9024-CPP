#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <string>
#include "BiTree.hpp"

#include "Queue.hpp"

/*
    Create a binary tree node.
 */
BiTreeNodePtr CreateBinaryTreeNode(long numVal, const char *nodeName, BiTreeNodePtr left, BiTreeNodePtr right) {
    BiTreeNodePtr pNode = new BiTreeNode;

    pNode->value.numVal = numVal;
    // If nodeName is not specified, we use the string representation of numVal as its node name.
    if (nodeName == nullptr) {
        pNode->value.name = std::to_string(numVal);
    } else {
        pNode->value.name = nodeName;
    }
    pNode->leftChild = left;
    pNode->rightChild = right;
    pNode->state = NodeState::NS_FROM_UP;
    pNode->visited = false;
    pNode->height = 1;   
    return pNode;
}

#if 0
BiTreeNodePtr CreateBinaryTree() {
    /*********************************  

           100
          /   \
        98    101
       /  \
     97    99

     *********************************/
#if 1
    // To be simple, let's manually create the binary tree. 
    BiTreeNodePtr leftLeft = CreateBinaryTreeNode(97, nullptr, nullptr, nullptr);
    BiTreeNodePtr leftRight = CreateBinaryTreeNode(99, nullptr, nullptr, nullptr);
    BiTreeNodePtr left = CreateBinaryTreeNode(98, nullptr, leftLeft, leftRight);
    BiTreeNodePtr right = CreateBinaryTreeNode(101, nullptr, nullptr, nullptr);
    BiTreeNodePtr root = CreateBinaryTreeNode(100, nullptr, left, right);
#else
    // To be simple, let's manually create the binary tree. 
    BiTreeNodePtr leftLeft = CreateBinaryTreeNode(97, "Node A", nullptr, nullptr);
    BiTreeNodePtr leftRight = CreateBinaryTreeNode(99, "Node C", nullptr, nullptr);
    BiTreeNodePtr left = CreateBinaryTreeNode(98, "Node B", leftLeft, leftRight);
    BiTreeNodePtr right = CreateBinaryTreeNode(101, "Node E", nullptr, nullptr);
    BiTreeNodePtr root = CreateBinaryTreeNode(100, "Node D", left, right);
#endif
    return root;
}
#endif

void ReleaseBinaryTree(BiTreeNodePtr root) {
    if (root) {
        ReleaseBinaryTree(root->leftChild);
        ReleaseBinaryTree(root->rightChild);
        delete root;
    }
}


void PreOrderTraversal(BiTreeNodePtr root, NodeVisitor visit) {
    if (root) {
        visit(root);
        PreOrderTraversal(root->leftChild, visit);    
        PreOrderTraversal(root->rightChild, visit);
    }
}


void InOrderTraversal(BiTreeNodePtr root, NodeVisitor visit) {
    if (root) {
        InOrderTraversal(root->leftChild, visit);
        visit(root);
        InOrderTraversal(root->rightChild, visit);
    }
}

void PostOrderTraversal(BiTreeNodePtr root, NodeVisitor visit) {
    if (root) {
        PostOrderTraversal(root->leftChild, visit);    
        PostOrderTraversal(root->rightChild, visit);
        visit(root);
    }
}



static constexpr int FILE_NAME_LEN = 255;

void GenOneImage(BiTreeNodePtr root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char seq[FILE_NAME_LEN + 1] = {0};
    snprintf(seq, FILE_NAME_LEN, "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    BiTree2Dot(root, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}

// e.g., "50_H=3_B=-1"
static std::string NodeLabel(BiTreeNodePtr pNode) {
    return pNode->value.name + "_H=" + std::to_string(pNode->height) 
           + "_B=" + std::to_string(BiTreeBalanceFactor(pNode));
}

static void DisplayVisited(std::ofstream &dotFile, BiTreeNodePtr root) {
    if (root) {
        if (root->visited) {
            dotFile << "\"" << NodeLabel(root) << "\" [color=red]\n";
        } else {
            dotFile << "\"" << NodeLabel(root) << "\"\n";
        }
        DisplayVisited(dotFile, root->leftChild);
        DisplayVisited(dotFile, root->rightChild);
    }
}

/*
    Dot Files

    We assume each node has a distinct key value.

   
          100
         /   \
       98    101
      /  \
    97    99
    

    digraph OutBiTree {    
    "100" -> {"98"} [label="L"]
    "100" -> {"101"} [label="R"]
    "98" -> {"97"} [label="L"]
    "98" -> {"99"} [label="R"]
    "97" [color=red]
    }  

    Force the left to right order of nodes.

    https://stackoverflow.com/questions/29864726/force-the-left-to-right-order-of-nodes-in-graphviz
 */

void BiTree2Dot(BiTreeNodePtr root, 
               const std::string &filePath,
               const std::string &graphName,
               bool displayVisited) {

    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "->";
        dotFile << "digraph " << graphName << " {\n";
        
        Queue<BiTreeNodePtr> queue;
        long hiddenNodeCnt = 0;
        const char *hiddenNodePrefix = "HD";
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                BiTreeNodePtr curNode = queue.Dequeue();
                if (!curNode->leftChild && !curNode->rightChild) {
                    continue;
                }

                if (curNode->leftChild) {
                    dotFile << "\"" << NodeLabel(curNode) << "\" " << edgeConnectorStr 
                            << " {\"" << NodeLabel(curNode->leftChild) << "\"} [label=\"L\"]\n";
                    queue.Enqueue(curNode->leftChild);
                } else {
                    dotFile << "\"" << NodeLabel(curNode) << "\" " << edgeConnectorStr 
                            << " {\"" << hiddenNodePrefix << hiddenNodeCnt << "\"} [label=\"L\"] [style=invis]\n";
                    dotFile << "\"" << hiddenNodePrefix << hiddenNodeCnt << "\" [style=invis]\n";
                    hiddenNodeCnt++;
                }

                if (curNode->rightChild) {
                    dotFile << "\"" << NodeLabel(curNode) << "\" " << edgeConnectorStr 
                            << " {\"" << NodeLabel(curNode->rightChild) << "\"} [label=\"R\"]\n";
                    queue.Enqueue(curNode->rightChild);
                } else {
                    dotFile << "\"" << NodeLabel(curNode) << "\" " << edgeConnectorStr 
                            << " {\"" << hiddenNodePrefix << hiddenNodeCnt << "\"} [label=\"R\"] [style=invis]\n";
                    dotFile << "\"" << hiddenNodePrefix << hiddenNodeCnt << "\" [style=invis]\n";
                    hiddenNodeCnt++;
                }            
                
            }
        }
        /*
        "0" [color=red]
         */
        if (displayVisited) {
            DisplayVisited(dotFile, root);
        }        
        dotFile << "}\n";
        // the file is closed automatically (RAII)
    }                
}

/////////////////////////////////// Binary Search Tree ///////////////////////////////////////////

int GetMax(int h1, int h2) {
    return (h1 > h2) ? h1: h2;
}

int BiTreeHeight(BiTreeNodePtr root) {
    if (root) {
        return root->height;
    } else {
        return 0;
    }
}

static void UpdateHeight(BiTreeNodePtr root) {
    if (root) {
        int max = GetMax(BiTreeHeight(root->leftChild), BiTreeHeight(root->rightChild));
        root->height = max + 1;
    }
}

int BiTreeBalanceFactor(BiTreeNodePtr root) {
    if (root) {        
        return BiTreeHeight(root->leftChild) - BiTreeHeight(root->rightChild);
    } else {
        return 0;
    }
}

/*
------------------------------------------------------------------------
  Before rotation                           After right rotation
------------------------------------------------------------------------                                         
      nodePtr                                nodePtr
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
void BiTreeRightRotate(BiTreeNodePtr &nodePtr) {
    BiTreeNodePtr pNodeC = nodePtr;
    BiTreeNodePtr pNodeA = pNodeC->leftChild;
    BiTreeNodePtr pNodeB = pNodeA->rightChild;

    pNodeA->rightChild = pNodeC;
    pNodeC->leftChild = pNodeB;
    // NodeC's height should be updated before NodeA's height
    UpdateHeight(pNodeC);
    UpdateHeight(pNodeA);
    // Let nodePtr point to NodeA
    nodePtr = pNodeA;
}

/*
-----------------------------------------------------------------------
  Before rotation                After left rotation
-----------------------------------------------------------------------                              
      nodePtr                     nodePtr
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
void BiTreeLeftRotate(BiTreeNodePtr &nodePtr) {
    BiTreeNodePtr pNodeA = nodePtr;
    BiTreeNodePtr pNodeC = pNodeA->rightChild;
    BiTreeNodePtr pNodeB = pNodeC->leftChild;

    pNodeC->leftChild = pNodeA;
    pNodeA->rightChild = pNodeB;
    // NodeA's height should be updated before NodeC's height
    UpdateHeight(pNodeA);
    UpdateHeight(pNodeC);
    // Let nodePtr point to NodeC
    nodePtr = pNodeC;
}

/*
    Rotate the subtree pointed to by nodePtr when necessary.

    root and cnt are used in generating images for visualizing the algorithms.

    We define:

    The balance factor of a tree node:

        BalanceFactor(pNode) = Height(pNode->left) - Height(pNode->right)

    The height of a empty tree (pNode == nullptr) is 0.
    BTW, some people define the height of the node (pointed to by pNode) to be -1 when pNode is nullptr.

    A tree node is left-heavy when its balance factor is larger than 0  (bf > 0).
    A tree node is right-heavy when its balance factor is smaller than 0 (bf < 0).
 */

static void BiTreeSelfBalance(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long &cnt, const char *graphName, const char *fileName) {
//static void BiTreeSelfBalance(BiTreeNodePtr &nodePtr) {
    BiTreeNodePtr pNode = nodePtr;
    assert(pNode);

    // calculate its balance factor
    int bFactor = BiTreeBalanceFactor(pNode);

    if (bFactor > 1 && BiTreeBalanceFactor(pNode->leftChild) >= 0) {
        /*
            Left-Left Case:  the unbalanced node is left-heavy, and its left child is left-heavy or in-balance

                             Suppose NodeC has a right child, NodeD.
                             When NodeD is deleted from the AVL Tree, NodeC becomes unbalanced.
                             But NodeC's left child (NodeA) can be in-balance when NodeB exists.

                        nodePtr
                            .
                            .
                            .
                            V
                          NodeC  (unbalanced node)
                           /    
                        NodeA  
                        /   \
                    Node0   NodeB (or nullptr)  
         */
        printf("Left-Left Case: Right Rotate\n");           
        BiTreeRightRotate(nodePtr);
    }
    else if (bFactor < -1 && BiTreeBalanceFactor(pNode->rightChild) <= 0) {
        /*
            Right-Right Case: the unbalanced node is right-heavy, and its right child is right-heavy or in-balance

                    nodePtr
                        .
                        .
                        .
                        V
                      NodeA  (unbalanced node)  
                         \
                        NodeC         
                        /   \
                    NodeB   Node0
                  (or nullptr)        
         */
        printf("Right-Right Case: Left Rotate\n");  
        BiTreeLeftRotate(nodePtr);
    }
    else if (bFactor > 1 && BiTreeBalanceFactor(pNode->leftChild) < 0) {
        /*
            Left-Right Case:  the unbalanced node is left-heavy, and its left child is right-heavy

                        nodePtr
                            .
                            .
                            .
                            V
                          NodeC   (unbalanced) 
                           /    
                        NodeA     
                           \
                          NodeB 

         */
        printf("Left-Right Case: Left Rotate + Right Rotate\n");  
        BiTreeLeftRotate(pNode->leftChild);
        cnt++;
        GenOneImage(root, graphName, fileName, cnt);   
        BiTreeRightRotate(nodePtr);
    }
    else if (bFactor < -1 && BiTreeBalanceFactor(pNode->rightChild) > 0) {
        /*
            Right-Left Case:  the unbalanced node is right-heavy, and its right child is left-heavy

                        nodePtr
                            .
                            .
                            .
                            V
                          NodeA  (unbalanced)   
                             \
                            NodeC   
                            /   
                        NodeB                                     
         */
        printf("Right-Left Case: Right Rotate + Left Rotate\n");  
        BiTreeRightRotate(pNode->rightChild);
        cnt++;
        GenOneImage(root, graphName, fileName, cnt);          
        BiTreeLeftRotate(nodePtr);
    }     
}

void BiTreeInsert(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal, const char *nodeName, long &cnt) {  
    BiTreeNodePtr pNode = nodePtr;
    const char *graphName = "BiTreeBiTreeInsert";
    const char *fileName = "images/BiTreeBiTreeInsert";
    if (pNode == nullptr) {
        BiTreeNodePtr tmp = CreateBinaryTreeNode(numVal, nodeName, nullptr, nullptr);
        nodePtr = tmp;
        printf("inserting %ld\n", numVal);
        return;
    } else {
        // on stack
        pNode->visited = true;
        if (numVal < pNode->value.numVal) {
            BiTreeInsert(root, pNode->leftChild, numVal, nodeName, cnt);
        } else if (numVal > pNode->value.numVal) {
            BiTreeInsert(root, pNode->rightChild, numVal, nodeName, cnt);
        } else {
            // If numVal is already in the binary search tree, do nothing.
            // off stack
            pNode->visited = false;
            return;
        }

        // recalculate and store its height
        pNode->height = 1 + GetMax(BiTreeHeight(pNode->leftChild), BiTreeHeight(pNode->rightChild));

        cnt++;
        GenOneImage(root, graphName, fileName, cnt);        

        BiTreeSelfBalance(root, nodePtr, cnt, graphName, fileName);
        // off stack
        pNode->visited = false;

#if 0        

        pNode->height = 1 + GetMax(BiTreeHeight(pNode->leftChild), BiTreeHeight(pNode->rightChild));

        cnt++;
        GenOneImage(root, graphName, fileName, cnt); 

        int bFactor = BiTreeBalanceFactor(pNode);

        if (bFactor > 1 && numVal < pNode->leftChild->value.numVal) {
            printf("Left Left Case: Right Rotate\n");           
            BiTreeRightRotate(nodePtr);
        }
        else if (bFactor < -1 && numVal > pNode->rightChild->value.numVal) {
            printf("Right Right Case: Left Rotate\n");
            BiTreeLeftRotate(nodePtr);
        }
        else if (bFactor > 1 && numVal > pNode->leftChild->value.numVal) {
            printf("Left Right Case: Left Rotate + Right Rotate\n");  
            BiTreeLeftRotate(pNode->leftChild);
            BiTreeRightRotate(nodePtr);

        }
        else if (bFactor < -1 && numVal < pNode->rightChild->value.numVal) {
            printf("Right Left Case: Right Rotate + Left Rotate\n"); 
            BiTreeRightRotate(pNode->rightChild);
            BiTreeLeftRotate(nodePtr);
        }
#endif        
    }
}

#if 0
BiTreeNodePtr BiTreeSearch(BiTreeNodePtr root, long numVal) {
    if (______Q1______) {
        return ______Q2______;
    } else if (numVal == root->value.numVal) {
        return ______Q3______;
    } else if (numVal < root->value.numVal) {
        return ______Q4______;
    } else { // numVal > root->value.numVal
        return ______Q5______;
    }
}
#endif

BiTreeNodePtr BiTreeMinValueNode(BiTreeNodePtr root) {
    BiTreeNodePtr cur = root;
    // Get the left-most node
    while ((cur != nullptr) && (cur->leftChild != nullptr)) {
        cur = cur->leftChild;
    }
    return cur;
}




// The parameter root is only used for generating the image of the binary search tree.
// In this recursive function, nodePtr might refer to a sub-tree in the BST.
void BiTreeDelete(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal, long &cnt) {
    //static long cnt = 0;
    const char *graphName = "BiTreeDelete";
    const char *fileName = "images/BiTreeDelete";
    BiTreeNodePtr pNode = nodePtr;
    if (pNode) {
        // It is on stack
        pNode->visited = true;
        if (numVal < pNode->value.numVal) {
            BiTreeDelete(root, pNode->leftChild, numVal, cnt);
        } else if (numVal > pNode->value.numVal) {
            BiTreeDelete(root, pNode->rightChild, numVal, cnt);
        } else {
            /************************************************************************
                If the node (to be deleted) has:

                    0 child:

                        leftChild == nullptr && rightChild == nullptr    // case 00

                    1 child:

                        leftChild == nullptr && rightChild != nullptr    // case 01

                        or 
                        leftChild != nullptr && rightChild == nullptr    // case 10
                 
                    2 children:

                        leftChild != nullptr && rightChild != nullptr    // case 11

             **************************************************************************/
            
            if (pNode->leftChild == nullptr) {   // case 00 and case 01
                BiTreeNodePtr tmp = pNode->rightChild;
                printf("deleting %ld\n", pNode->value.numVal);
                delete pNode;
                nodePtr = tmp;                
            } else if (pNode->rightChild == nullptr) { // case 10
                BiTreeNodePtr tmp = pNode->leftChild;
                printf("deleting %ld\n", pNode->value.numVal);      
                delete pNode;
                nodePtr = tmp;              
            } else {
                // case 11:  with two children
                // Get pNode's in-order successor, which is left-most node in its right sub-tree.
                BiTreeNodePtr pSuccessor = BiTreeMinValueNode(pNode->rightChild);

                // (Swapping is done for clearer debugging output)
                // Swap the values of the node pointed to by pNode and its in-order successor              
                NodeValue val = pNode->value;
                // Copy the successor's value (this copy is necessary)
                pNode->value = pSuccessor->value;
                pSuccessor->value = val;

                // Display the inconsistent state
                cnt++;
                GenOneImage(root, graphName, fileName, cnt);
                
                // Now, numVal is in right sub-tree. Let us recursively delete it.
                // Temporarily, the whole binary search tree is at an inconsistent state.
                // It will become consistent when the deletion is really done.
                BiTreeDelete(root, pNode->rightChild, pSuccessor->value.numVal, cnt);
            }
        }
        // 
        pNode = nodePtr;
        // If it is nullptr, just return.
        if (pNode == nullptr) {            
            return;
        }

        // recalculate and store its height
        pNode->height = 1 + GetMax(BiTreeHeight(pNode->leftChild), BiTreeHeight(pNode->rightChild));
        cnt++;
        GenOneImage(root, graphName, fileName, cnt);        

        BiTreeSelfBalance(root, nodePtr, cnt, graphName, fileName);
        // It is not on stack
        pNode->visited = false;    
    }
}

