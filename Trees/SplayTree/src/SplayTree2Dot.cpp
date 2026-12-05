#include <cstdio>
#include <cstdlib>
#include <fstream>
#include "SplayTree.hpp"

/////////////////////////////// SplayTree2Dot ///////////////////////////////////////////

static long hiddenNodeId;

// "%p"-like representation of an address (also used for the ids of hidden nodes)
static const void *Addr(const void *p) { return p; }
static const void *Addr(long id) { return reinterpret_cast<const void *>(id); }

static void PrintSplayTreeInDot(std::ofstream &dotFile, SplayTreeNode *root) {
    
    if (root) {
        // node
        dotFile << "\"" << Addr(root) << "\"  [label=\"" << root->k << "\"] \n";

        if (!root->left && !root->right) {
            return;
        }        
        // left edge
        if (root->left) {
            dotFile << "\"" << Addr(root) << "\" -> {\"" << Addr(root->left) << "\"} [label=\"L\"]\n";
        } else {
            hiddenNodeId++;
            dotFile << "\"" << Addr(root) << "\" -> {\"" << Addr(hiddenNodeId) << "\"} [label=\"L\"] [style=invis]\n";
            dotFile << "\"" << Addr(hiddenNodeId) << "\" [style=invis]\n";
        }
        // right edge
        if (root->right) {
            dotFile << "\"" << Addr(root) << "\" -> {\"" << Addr(root->right) << "\"} [label=\"R\"]\n";
        } else {
            hiddenNodeId++;
            dotFile << "\"" << Addr(root) << "\" -> {\"" << Addr(hiddenNodeId) << "\"} [label=\"R\"] [style=invis]\n";
            dotFile << "\"" << Addr(hiddenNodeId) << "\" [style=invis]\n";
        }

        PrintSplayTreeInDot(dotFile, root->left);
        PrintSplayTreeInDot(dotFile, root->right);
    }   
}

/*
    Convert a splay tree to a dot file
 */
void SplayTree2Dot(SplayTreeNode *root, const std::string &filePath, const std::string &graphName, bool displayVisited, const std::string &comment) {
    (void) displayVisited;
    hiddenNodeId = 0;
    std::ofstream dotFile(filePath);
    if (dotFile) {
        dotFile << "digraph " << graphName << " {\n";
        PrintSplayTreeInDot(dotFile, root); 
        dotFile << "\nlabel=\"\n\n" << comment << "\"\n";
        dotFile << "}\n";
    }                
}


void SplayTreeGenOneImage(SplayTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo, const std::string &comment) {
    char seq[32] = {0};
    snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    SplayTree2Dot(root, dotFileName, graphName, true, comment);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}
