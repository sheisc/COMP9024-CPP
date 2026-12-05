#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include "BiTree.hpp"

#include "Queue.hpp"

/*
    Create a binary tree node.
 */
BiTreeNodePtr CreateBinaryTreeNode(long numVal, const char *nodeName, BiTreeNodePtr left, BiTreeNodePtr right) {
    BiTreeNodePtr pNode = new BiTreeNode();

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


void PreOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit) {
    if (root) {
        visit(root);
        PreOrderTraversal(root->leftChild, visit);
        PreOrderTraversal(root->rightChild, visit);
    }
}


void InOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit) {
    if (root) {
        InOrderTraversal(root->leftChild, visit);
        visit(root);
        InOrderTraversal(root->rightChild, visit);
    }
}

void PostOrderTraversal(BiTreeNodePtr root, const NodeVisitor &visit) {
    if (root) {
        PostOrderTraversal(root->leftChild, visit);
        PostOrderTraversal(root->rightChild, visit);
        visit(root);
    }
}


void GenOneImage(BiTreeNodePtr root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char suffix[32] = {0};
    std::snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    BiTree2Dot(root, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());

}

static void DisplayVisited(FILE *dotFile, BiTreeNodePtr root) {
    if (root) {
        if (root->visited) {
            std::fprintf(dotFile, "\"%s\" [color=red]\n", root->value.name.c_str());
        } else {
            std::fprintf(dotFile, "\"%s\"\n", root->value.name.c_str());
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

    FILE *dotFile = std::fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "->";
        std::fprintf(dotFile, "digraph %s {\n", graphName.c_str());

        Queue queue;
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
                    std::fprintf(dotFile, "\"%s\" %s {\"%s\"} [label=\"L\"]\n",
                                 curNode->value.name.c_str(),
                                 edgeConnectorStr,
                                 curNode->leftChild->value.name.c_str());
                    queue.Enqueue(curNode->leftChild);
                } else {
                    std::fprintf(dotFile, "\"%s\" %s {\"%s%ld\"} [label=\"L\"] [style=invis]\n",
                                 curNode->value.name.c_str(),
                                 edgeConnectorStr,
                                 hiddenNodePrefix,
                                 hiddenNodeCnt);
                    std::fprintf(dotFile, "\"%s%ld\" [style=invis]\n", hiddenNodePrefix, hiddenNodeCnt);
                    hiddenNodeCnt++;
                }
                if (curNode->rightChild) {
                    std::fprintf(dotFile, "\"%s\" %s {\"%s\"} [label=\"R\"]\n",
                                 curNode->value.name.c_str(),
                                 edgeConnectorStr,
                                 curNode->rightChild->value.name.c_str());
                    queue.Enqueue(curNode->rightChild);
                } else {
                    std::fprintf(dotFile, "\"%s\" %s {\"%s%ld\"} [label=\"R\"] [style=invis]\n",
                                 curNode->value.name.c_str(),
                                 edgeConnectorStr,
                                 hiddenNodePrefix,
                                 hiddenNodeCnt);
                    std::fprintf(dotFile, "\"%s%ld\" [style=invis]\n", hiddenNodePrefix, hiddenNodeCnt);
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
        std::fprintf(dotFile, "}\n");
        std::fclose(dotFile);
    }
}

/////////////////////////////////// Binary Search Tree ///////////////////////////////////////////

// nodePtr is a reference to a pointer (in C: BiTreeNodePtr *pNodePtr),
// so assigning to it updates the root or the parent's leftChild/rightChild.
void BiTreeInsert(BiTreeNodePtr &nodePtr, long numVal, const char *nodeName) {
    BiTreeNodePtr pNode = nodePtr;
    if (pNode == nullptr) {
        BiTreeNodePtr tmp = CreateBinaryTreeNode(numVal, nodeName, nullptr, nullptr);
        nodePtr = tmp;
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
void BiTreeDelete(BiTreeNodePtr &root, BiTreeNodePtr &nodePtr, long numVal) {
    static long cnt = 0;

    BiTreeNodePtr pNode = nodePtr;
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
                BiTreeNodePtr tmp = pNode->rightChild;
                std::printf("deleting %ld\n", pNode->value.numVal);
                delete pNode;
                nodePtr = tmp;

                cnt++;
                GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
            } else if (pNode->rightChild == nullptr) { // case 10
                BiTreeNodePtr tmp = pNode->leftChild;
                std::printf("deleting %ld\n", pNode->value.numVal);
                delete pNode;
                nodePtr = tmp;

                cnt++;
                GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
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
                GenOneImage(root, "BiTreeDelete", "images/BiTreeDelete", cnt);
                // Now, numVal is in right sub-tree. Let us recursively delete it.
                // Temporarily, the whole binary search tree is at an inconsistent state.
                // It will become consistent when the deletion is really done.
                BiTreeDelete(root, pNode->rightChild, pSuccessor->value.numVal);
            }
        }
    }
}
