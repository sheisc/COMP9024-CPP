#include <cstdio>     // snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include "RBTree2Dot.hpp"
#include "RedBlackTree.hpp"
#include "BTree.hpp"
#include "Queue.hpp"

static long hiddenNodeId;

// "%p"-like representation of the id of a hidden node
static const void *HiddenId(long id) { return reinterpret_cast<const void *>(id); }

void RBTreeGenOneImage(RBTreeNodePtr root, const std::string &graphName, const std::string &fileName, long seqNo, const std::string &comment, long nodeKey) {
    char seq[32] = {0};
    snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    hiddenNodeId = 0;
    RedBlackTree2Dot(root, dotFileName, graphName, true, comment, nodeKey);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}

static void DisplayVisited(std::ofstream &dotFile, RBTreeNodePtr root) {
    if (root) {
        const char *visitedShape = "";
        if (root->visited) {
            visitedShape = "[shape=box]";
        }
        const void *p = root;
        if (root->color == NodeColor::RED) { 
            dotFile << "\"" << p << "\" [label=\"" << root->value.numVal 
                    << "\"] [color=orangered] [style=filled] " << visitedShape << "\n";
        } else {
            dotFile << "\"" << p << "\" [label=\"" << root->value.numVal 
                    << "\"] [color=grey] [style=filled] " << visitedShape << "\n";
        }

        DisplayVisited(dotFile, root->left);
        DisplayVisited(dotFile, root->right);
    }   
}

/*
    Convert a reg-black tree to a dot file
 */
void RedBlackTree2Dot(RBTreeNodePtr root, 
                      const std::string &filePath,
                      const std::string &graphName,
                      bool displayVisited,
                      const std::string &comment,
                      long nodeKey) {
    (void) displayVisited;
    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        dotFile << "digraph " << graphName << " {\n";
        
        Queue<RBTreeNodePtr> queue;
   
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                RBTreeNodePtr curNode = queue.Dequeue();
                if (!curNode->left && !curNode->right) {
                    continue;
                }
                const void *p = curNode;
                // edges
                if (curNode->left) {
                    dotFile << "\"" << p << "\" -> {\"" << static_cast<const void *>(curNode->left) << "\"} [label=\"L\"]\n";
                    queue.Enqueue(curNode->left);
                } else {
                    hiddenNodeId++;
                    dotFile << "\"" << p << "\" -> {\"" << HiddenId(hiddenNodeId) << "\"}  [label=\"L\"] [style=invis]\n";
                    dotFile << "\"" << HiddenId(hiddenNodeId) << "\" [style=invis]\n";
                }

                if (curNode->right) {
                    dotFile << "\"" << p << "\" -> {\"" << static_cast<const void *>(curNode->right) << "\"}  [label=\"R\"]\n";
                    queue.Enqueue(curNode->right);
                } else {
                    hiddenNodeId++;
                    dotFile << "\"" << p << "\" -> {\"" << HiddenId(hiddenNodeId) << "\"}  [label=\"R\"] [style=invis]\n";
                    dotFile << "\"" << HiddenId(hiddenNodeId) << "\" [style=invis]\n";
                }            
            }
        }
        // nodes
        DisplayVisited(dotFile, root);
        dotFile << "\nlabel=\"\n\n" << comment << ": node " << nodeKey << "\"\n";
        dotFile << "}\n";
    }                
}
