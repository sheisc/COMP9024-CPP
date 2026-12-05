#include <cstdio>     // snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include "RedBlackTree.hpp"
#include "RBTree2Dot.hpp"


static long hiddenNodeId;

// "%p"-like representation of the id of a hidden node
static const void *HiddenId(long id) { return reinterpret_cast<const void *>(id); }

static void PrintRBTreeInDot(std::ofstream &dotFile, RBTreeNode *root) {
    
    if (root) {
        const void *p = root;
        if (root->color == NodeColor::RED) { 
            dotFile << "\"" << p << "\" [color=orangered] [style=filled] [label=\"" 
                    << root->k << "_H=" << RBTreeBlackHeight(root) << "\"] \n";
        } else {
            dotFile << "\"" << p << "\" [color=grey] [style=filled] [label=\"" 
                    << root->k << "_H=" << RBTreeBlackHeight(root) << "\"] \n";
        }
        if (!root->left && !root->right) {
            return;
        }        
        if (root->left) {
            dotFile << "\"" << p << "\" -> {\"" << static_cast<const void *>(root->left) << "\"} [label=\"L\"]\n";
        } else {
            hiddenNodeId++;
            dotFile << "\"" << p << "\" -> {\"" << HiddenId(hiddenNodeId) << "\"} [label=\"L\"] [style=invis]\n";
            dotFile << "\"" << HiddenId(hiddenNodeId) << "\" [style=invis]\n";
        }
        if (root->right) {
            dotFile << "\"" << p << "\" -> {\"" << static_cast<const void *>(root->right) << "\"} [label=\"R\"]\n";
        } else {
            hiddenNodeId++;
            dotFile << "\"" << p << "\" -> {\"" << HiddenId(hiddenNodeId) << "\"} [label=\"R\"] [style=invis]\n";
            dotFile << "\"" << HiddenId(hiddenNodeId) << "\" [style=invis]\n";
        }

        PrintRBTreeInDot(dotFile, root->left);
        PrintRBTreeInDot(dotFile, root->right);
    }   
}

/*
    Convert a reg-black tree to a dot file
 */
void RedBlackTree2Dot(RBTree *pRBTree, const std::string &filePath, const std::string &graphName, bool displayVisited) {
    (void) displayVisited;
    RBTreeNode *root = RBTreeGetRoot(pRBTree);
    hiddenNodeId = 0;
    std::ofstream dotFile(filePath);
    if (dotFile) {
        dotFile << "digraph " << graphName << " {\n";
        PrintRBTreeInDot(dotFile, root); 
        dotFile << "}\n";
    }                
}


void RBTreeGenOneImage(RBTree *pRBTree, const std::string &graphName, const std::string &fileName, long seqNo) {
    char seq[32] = {0};
    snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    RedBlackTree2Dot(pRBTree, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}
