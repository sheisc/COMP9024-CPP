#include <cstdio>     // printf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include "BiTree.hpp"
#include "Stack.hpp"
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
    return pNode;
}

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

void ReleaseBinaryTree(BiTreeNodePtr root) {
    if (root) {
        ReleaseBinaryTree(root->leftChild);
        ReleaseBinaryTree(root->rightChild);
        delete root;
    }
}

void ResetNodeState(BiTreeNodePtr root) {
    if (root) {
        ResetNodeState(root->leftChild);
        ResetNodeState(root->rightChild);
        root->visited = false;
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

void PreOrderTraversal2(BiTreeNodePtr root, NodeVisitor visit) {
    static long cnt = 0;    

    if (root) {
        // The stack is released automatically when it goes out of scope (RAII)
        Stack<BiTreeNodePtr> stack;
        root->state = NodeState::NS_FROM_UP;

        GenOneImage(root, "PreOrderTraversal2", "images/PreOrderTraversal2", cnt);

        stack.Push(root);
        while (!stack.IsEmpty()) {
            BiTreeNodePtr curNode = stack.Peek();
            switch (curNode->state) {
            case NodeState::NS_FROM_UP:
                visit(curNode);
                cnt++;
                GenOneImage(root, "PreOrderTraversal2", "images/PreOrderTraversal2", cnt);        
                // When curNode becomes the top node again, it means we have visited its left sub-tree.
                curNode->state = NodeState::NS_FROM_LEFT;
                // Push its left child (if existing)
                if (curNode->leftChild) {
                    curNode->leftChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->leftChild);
                }
                break;
            case NodeState::NS_FROM_LEFT:
                // When curNode becomes the top node again, it means we have visited its right sub-tree.
                curNode->state = NodeState::NS_FROM_RIGHT;
                if (curNode->rightChild) {
                    curNode->rightChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->rightChild);
                }
                break;
            case NodeState::NS_FROM_RIGHT:
                // We can pop the node now
                stack.Pop();
                break;
            default:
                break;
            }
        }
    }
} 

#if 0

/*
    Please complete the code in Q1-Q5.

    Non-recursive in-order traversal.
 */
void InOrderTraversal2(BiTreeNodePtr root, NodeVisitor visit) {
    if (root) {
        Stack<BiTreeNodePtr> stack;
        root->state = NodeState::NS_FROM_UP;

        stack.Push(root);
        while (!stack.IsEmpty()) {
            BiTreeNodePtr curNode = stack.Peek();
            
            switch (curNode->state) {
            case NodeState::NS_FROM_UP:
                ______Q1______;
                if (curNode->leftChild) {
                    ______Q2______;
                    stack.Push(curNode->leftChild);
                }
                break;
            case NodeState::NS_FROM_LEFT:
                ______Q3______;
                ______Q4______;
                if (curNode->rightChild) {
                    curNode->rightChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->rightChild);
                }
                break;
            case NodeState::NS_FROM_RIGHT:
                ______Q5______;
                break;
            default:
                break;
            }
        }
    }
}
#endif

void PostOrderTraversal2(BiTreeNodePtr root, NodeVisitor visit) {
    static long cnt = 0;

    if (root) {
        Stack<BiTreeNodePtr> stack;
        root->state = NodeState::NS_FROM_UP;

        GenOneImage(root, "PostOrderTraversal2", "images/PostOrderTraversal2", cnt);

        stack.Push(root);
        while (!stack.IsEmpty()) {
            BiTreeNodePtr curNode = stack.Peek();
            switch (curNode->state) {
            case NodeState::NS_FROM_UP:
                // When curNode becomes the top node again, it means we have visited its left sub-tree.          
                curNode->state = NodeState::NS_FROM_LEFT;
                // Push its left child (if existing)
                if (curNode->leftChild) {
                    curNode->leftChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->leftChild);
                }
                break;
            case NodeState::NS_FROM_LEFT:
                // when curNode becomes the top node again, it means we have visited its right sub-tree.
                curNode->state = NodeState::NS_FROM_RIGHT;
                // Push its right child (if existing)
                if (curNode->rightChild) {
                    curNode->rightChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->rightChild);
                }
                break;
            case NodeState::NS_FROM_RIGHT:
                visit(curNode);
                cnt++;
                GenOneImage(root, "PostOrderTraversal2", "images/PostOrderTraversal2", cnt);
                // We can pop the node now
                stack.Pop();
                break;
            default:
                break;
            }
        }
    }
}



void NonRecursiveTraversal(BiTreeNodePtr root, NodeVisitor visit, NodeState whenToVisit) {
    if (root) {
        Stack<BiTreeNodePtr> stack;
        root->state = NodeState::NS_FROM_UP;

        stack.Push(root);
        while (!stack.IsEmpty()) {
            BiTreeNodePtr curNode = stack.Peek();
            if (curNode->state == whenToVisit) {
                visit(curNode);
            }
            switch (curNode->state) {
            case NodeState::NS_FROM_UP:
                // When curNode becomes the top node again, it means we have visited its left sub-tree.          
                curNode->state = NodeState::NS_FROM_LEFT;
                // Push its left child (if existing)
                if (curNode->leftChild) {
                    curNode->leftChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->leftChild);
                }
                break;
            case NodeState::NS_FROM_LEFT:
                // when curNode becomes the top node again, it means we have visited its right sub-tree.
                curNode->state = NodeState::NS_FROM_RIGHT;
                // Push its right child (if existing)
                if (curNode->rightChild) {
                    curNode->rightChild->state = NodeState::NS_FROM_UP;
                    stack.Push(curNode->rightChild);
                }
                break;
            case NodeState::NS_FROM_RIGHT:
                // We can pop the node now
                stack.Pop();
                break;
            default:
                break;
            }
        }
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

static void DisplayVisited(std::ofstream &dotFile, BiTreeNodePtr root) {
    if (root) {
        if (root->visited) {
            dotFile << "\"" << root->value.name << "\" [color=red]\n";
        }
        DisplayVisited(dotFile, root->leftChild);
        DisplayVisited(dotFile, root->rightChild);
    }
}


/*
    Dot Files

    We simple assume each node has a distinct key value.

   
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
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                BiTreeNodePtr curNode = queue.Dequeue();
                if (curNode->leftChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->leftChild->value.name << "\"} [label=\"L\"]\n";
                    queue.Enqueue(curNode->leftChild);
                }
                if (curNode->rightChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->rightChild->value.name << "\"} [label=\"R\"]\n";
                    queue.Enqueue(curNode->rightChild);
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
        // the file is closed automatically when dotFile goes out of scope (RAII)
    }                
}
