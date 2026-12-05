#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <string>
#include <utility>    // std::move()
#include "BiTree.hpp"
#include "Queue.hpp"

/*
  Create a binary tree node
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
    BiTreeNodePtr left = CreateBinaryTreeNode(98, nullptr, std::move(leftLeft), std::move(leftRight));
    BiTreeNodePtr right = CreateBinaryTreeNode(101, nullptr, nullptr, nullptr);
    BiTreeNodePtr root = CreateBinaryTreeNode(100, nullptr, std::move(left), std::move(right));
#else
    // To be simple, let's manually create the binary tree. 
    BiTreeNodePtr leftLeft = CreateBinaryTreeNode(97, "Node A", nullptr, nullptr);
    BiTreeNodePtr leftRight = CreateBinaryTreeNode(99, "Node C", nullptr, nullptr);
    BiTreeNodePtr left = CreateBinaryTreeNode(98, "Node B", std::move(leftLeft), std::move(leftRight));
    BiTreeNodePtr right = CreateBinaryTreeNode(101, "Node E", nullptr, nullptr);
    BiTreeNodePtr root = CreateBinaryTreeNode(100, "Node D", std::move(left), std::move(right));
#endif
    return root;
}

void ReleaseBinaryTree(BiTreeNodePtr &root) {
    // unique_ptr releases the left and right subtrees recursively (postorder)
    root.reset();
}


constexpr int FILE_NAME_LEN = 255;

void GenOneImage(const BiTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char suffix[FILE_NAME_LEN + 1] = {0};
    snprintf(suffix, FILE_NAME_LEN, "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    BiTree2Dot(root, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    [[maybe_unused]] int ret = system(command.c_str()); 

}

static void DisplayVisited(std::ofstream &dotFile, const BiTreeNode *root) {
    if (root) {
        if (root->visited) {
            dotFile << "\"" << root->value.name << "\" [color=red]\n";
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
    

    digraph OurBiTree {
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
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                const BiTreeNode *curNode = queue.Dequeue();
                if (curNode->leftChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->leftChild->value.name << "\"} [label=\"L\"]\n";
                    queue.Enqueue(curNode->leftChild.get());
                }
                if (curNode->rightChild) {
                    dotFile << "\"" << curNode->value.name << "\" " << edgeConnectorStr
                            << " {\"" << curNode->rightChild->value.name << "\"} [label=\"R\"]\n";
                    queue.Enqueue(curNode->rightChild.get());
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
