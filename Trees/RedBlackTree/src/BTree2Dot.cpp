#include <cstdio>     // snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include "RedBlackTree.hpp"
#include "BTree.hpp"
#include "BTree2Dot.hpp"
#include "Queue.hpp"

void BTreeGenOneImage(BTreeNode *root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char seq[32] = {0};
    snprintf(seq, sizeof(seq), "_%04ld", seqNo);
    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    BTree2Dot(root, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}



/*
    Convert a B-tree to a dot file
 */
void BTree2Dot(BTreeNode *root, 
               const std::string &filePath,
               const std::string &graphName,
               bool displayVisited) {
    (void) displayVisited;
    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        const char *edgeConnectorStr = "->";
        dotFile << "digraph " << graphName << " {\n";
        
        Queue<BTreeNode *> queue;
   
        if (root) {
            queue.Enqueue(root);
            while (!queue.IsEmpty()) {
                BTreeNode *curNode = queue.Dequeue();

                long nc = GetNumberOfChildren(curNode);
                std::string nodeName = GetBTreeNodeName(curNode);
                for (long i = 0; i < nc; i++) {
                    if (curNode->children[i]) {
                        std::string childName = GetBTreeNodeName(curNode->children[i]);
                        dotFile << "\"" << nodeName << "\" " << edgeConnectorStr 
                                << " {\"" << childName << "\"} \n";
                        queue.Enqueue(curNode->children[i]);
                    }
                }
                const char *visitedShape = "";
                if (root->visited) {
                    visitedShape = "[shape=box]";
                }
                dotFile << "\"" << nodeName << "\" " << visitedShape << "\n";
            }
        }
        dotFile << "}\n";
    }                
}
