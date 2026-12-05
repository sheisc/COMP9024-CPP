#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <string>
#include <utility>    // std::move() and std::swap()
#include "BiTree.hpp"

#include "Queue.hpp"

/*
    Create a binary tree node.
 */
BiTreeNodePtr CreateBinaryTreeNode(long numVal, const char *nodeName, BiTreeNodePtr left, BiTreeNodePtr right) {
    auto pNode = std::make_unique<BiTreeNode>();
    pNode->value.numVal = numVal;
    // If nodeName is not specified, we use the string representation of numVal as its node name.
    if (nodeName == nullptr) {
        pNode->value.name = std::to_string(numVal);
    } else {
        pNode->value.name = nodeName;
    }
    pNode->leftChild = std::move(left);
    pNode->rightChild = std::move(right);
    pNode->state = NodeState::NS_FROM_UP;
    pNode->visited = false;   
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
    // To be simple, let's manually create the binary tree. 
    BiTreeNodePtr leftLeft = CreateBinaryTreeNode(97, nullptr, nullptr, nullptr);
    BiTreeNodePtr leftRight = CreateBinaryTreeNode(99, nullptr, nullptr, nullptr);
    BiTreeNodePtr left = CreateBinaryTreeNode(98, nullptr, std::move(leftLeft), std::move(leftRight));
    BiTreeNodePtr right = CreateBinaryTreeNode(101, nullptr, nullptr, nullptr);
    BiTreeNodePtr root = CreateBinaryTreeNode(100, nullptr, std::move(left), std::move(right));
    return root;
}
#endif

void ReleaseBinaryTree(BiTreeNodePtr &root) {
    // unique_ptr releases the left and right subtrees recursively (postorder)
    root.reset();
}


void PreOrderTraversal(BiTreeNode *root, NodeVisitor visit) {
    if (root) {
        visit(root);
        PreOrderTraversal(root->leftChild.get(), visit);    
        PreOrderTraversal(root->rightChild.get(), visit);
    }
}


void InOrderTraversal(BiTreeNode *root, NodeVisitor visit) {
    if (root) {
        InOrderTraversal(root->leftChild.get(), visit);
        visit(root);
        InOrderTraversal(root->rightChild.get(), visit);
    }
}

void PostOrderTraversal(BiTreeNode *root, NodeVisitor visit) {
    if (root) {
        PostOrderTraversal(root->leftChild.get(), visit);    
        PostOrderTraversal(root->rightChild.get(), visit);
        visit(root);
    }
}



constexpr int FILE_NAME_LEN = 255;

void GenOneImage(const BiTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char suffix[FILE_NAME_LEN + 1] = {0};
    snprintf(suffix, FILE_NAME_LEN, "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    BiTree2Dot(root, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    [[maybe_unused]] int ret = system(command.c_str()); 

}

static void DisplayVisited(std::ofstream &dotFile, const BiTreeNode *root) {
    if (root) {
        if (root->visited) {
            dotFile << "\"" << root->value.name << "\" [color=red]\n";
        } else {
            dotFile << "\"" << root->value.name << "\"\n";
        }
        DisplayVisited(dotFile, root->leftChild.get());
        DisplayVisited(dotFile, root->rightChild.get());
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

void BiTree2Dot(const BiTreeNode *root, 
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
        
        Queue<const BiTreeNode *> queue;
        long hiddenNodeCnt = 0;
        const char *hiddenNodePrefix = "HD";        
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                const BiTreeNode *curNode = queue.Dequeue();
                if (!curNode->leftChild && !curNode->rightChild) {
                    continue;
                }                

                if (curNode->leftChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->leftChild->value.name << "\"} [label=\"L\"]\n";
                    queue.Enqueue(curNode->leftChild.get());
                } else {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << hiddenNodePrefix << hiddenNodeCnt << "\"} [label=\"L\"] [style=invis]\n";
                    dotFile << "\"" << hiddenNodePrefix << hiddenNodeCnt << "\" [style=invis]\n";
                    hiddenNodeCnt++;
                }
                if (curNode->rightChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->rightChild->value.name << "\"} [label=\"R\"]\n";
                    queue.Enqueue(curNode->rightChild.get());
                } else {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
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
        // The file is closed automatically by the destructor of std::ofstream (RAII)
    }                
}

/////////////////////////////////// Binary Search Tree ///////////////////////////////////////////

// nodePtr is a reference to the owning pointer (in C: a pointer to a pointer),
// so that we can link a new node into its parent (or set the root).
void BiTreeInsert(BiTreeNodePtr &nodePtr, long numVal, const char *nodeName) {  
    BiTreeNode *pNode = nodePtr.get();
    if (pNode == nullptr) {
        BiTreeNodePtr tmp = CreateBinaryTreeNode(numVal, nodeName, nullptr, nullptr);
        nodePtr = std::move(tmp);
    } else {
        if (numVal < pNode->value.numVal) {
            BiTreeInsert(pNode->leftChild, numVal, nodeName);
        } else if (numVal > pNode->value.numVal) {
            BiTreeInsert(pNode->rightChild, numVal, nodeName);
        } else {
            // If numVal is already in the binary search tree, do nothing.
        }
    }  
}

BiTreeNodePtr BiTreeInsert2(BiTreeNodePtr pNode, long numVal, const char *nodeName) {  
    if (pNode == nullptr) {
        BiTreeNodePtr tmp = CreateBinaryTreeNode(numVal, nodeName, nullptr, nullptr);
        return tmp;
    } else {
        if (numVal < pNode->value.numVal) {
            pNode->leftChild = BiTreeInsert2(std::move(pNode->leftChild), numVal, nodeName);
        } else if (numVal > pNode->value.numVal) {
            pNode->rightChild = BiTreeInsert2(std::move(pNode->rightChild), numVal, nodeName);
        } else {
            // If numVal is already in the binary search tree, do nothing.
        }
        return pNode;
    }  
}

#if 0
BiTreeNode *BiTreeSearch(BiTreeNode *root, long numVal) {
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

BiTreeNode *BiTreeMinValueNode(BiTreeNode *root) {
    BiTreeNode *cur = root;
    // Get the left-most node
    while ((cur != nullptr) && (cur->leftChild != nullptr)) {
        cur = cur->leftChild.get();
    }
    return cur;
}

// The parameter root is only used for generating the image of the binary search tree.
// In this recursive function, nodePtr might refer to a sub-tree in the BST.
void BiTreeDelete(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal) {
    static long cnt = 0;

    BiTreeNode *pNode = nodePtr.get();
    if (pNode) {
        if (numVal < pNode->value.numVal) {
            BiTreeDelete(root, pNode->leftChild, numVal);
        } else if (numVal > pNode->value.numVal) {
            BiTreeDelete(root, pNode->rightChild, numVal);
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
                BiTreeNodePtr tmp = std::move(pNode->rightChild);
                printf("deleting %ld\n", pNode->value.numVal);
                // The old node is freed when nodePtr takes ownership of tmp
                nodePtr = std::move(tmp);

                cnt++;
                GenOneImage(root.get(), "BiTreeDelete", "images/BiTreeDelete", cnt);
            } else if (pNode->rightChild == nullptr) { // case 10
                BiTreeNodePtr tmp = std::move(pNode->leftChild);
                printf("deleting %ld\n", pNode->value.numVal);      
                // The old node is freed when nodePtr takes ownership of tmp
                nodePtr = std::move(tmp);

                cnt++;
                GenOneImage(root.get(), "BiTreeDelete", "images/BiTreeDelete", cnt);                
            } else {
                // case 11:  with two children
                // Get pNode's in-order successor, which is left-most node in its right sub-tree.
                BiTreeNode *pSuccessor = BiTreeMinValueNode(pNode->rightChild.get());

                // (Swapping is done for clearer debugging output)
                // Swap the values of the node pointed to by pNode and its in-order successor              
                std::swap(pNode->value, pSuccessor->value);

                // Display the inconsistent state
                cnt++;
                GenOneImage(root.get(), "BiTreeDelete", "images/BiTreeDelete", cnt);
                // Now, numVal is in right sub-tree. Let us recursively delete it.
                // Temporarily, the whole binary search tree is at an inconsistent state.
                // It will become consistent when the deletion is really done.
                BiTreeDelete(root, pNode->rightChild, pSuccessor->value.numVal);
            }
        }
    }
}


// In this recursive function, pNode might point to a sub-tree in the BST.
BiTreeNodePtr BiTreeDelete2(BiTreeNodePtr pNode, long numVal) {
    if (pNode) {
        if (numVal < pNode->value.numVal) {
            pNode->leftChild = BiTreeDelete2(std::move(pNode->leftChild), numVal);
        } else if (numVal > pNode->value.numVal) {
            pNode->rightChild = BiTreeDelete2(std::move(pNode->rightChild), numVal);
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
                BiTreeNodePtr tmp = std::move(pNode->rightChild);
                printf("deleting %ld\n", pNode->value.numVal);
                // pNode (the deleted node) is freed automatically when this function returns
                return tmp;

            } else if (pNode->rightChild == nullptr) { // case 10
                BiTreeNodePtr tmp = std::move(pNode->leftChild);
                printf("deleting %ld\n", pNode->value.numVal);      
                // pNode (the deleted node) is freed automatically when this function returns
                return tmp;            
            } else {
                // case 11:  with two children
                // Get pNode's in-order successor, which is left-most node in its right sub-tree.
                BiTreeNode *pSuccessor = BiTreeMinValueNode(pNode->rightChild.get());

                // (Swapping is done for clearer debugging output)
                // Swap the values of the node pointed to by pNode and its in-order successor              
                std::swap(pNode->value, pSuccessor->value);


                // Now, numVal is in right sub-tree. Let us recursively delete it.
                // Temporarily, the whole binary search tree is at an inconsistent state.
                // It will become consistent when the deletion is really done.
                pNode->rightChild = BiTreeDelete2(std::move(pNode->rightChild), pSuccessor->value.numVal);
            }
        }
        return pNode;
    } else {
        return nullptr;
    }
}
