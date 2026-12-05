#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include <fstream>    // std::ofstream
#include <string>
#include "BPlusTree.hpp"
#include "BPlusTree2Dot.hpp"


constexpr int FILE_NAME_LEN = 255;

void BPlusTreeGenOneImage(const BPlusTree *pBPlusTree, const std::string &graphName, const std::string &fileName, long seqNo) {
    char suffix[FILE_NAME_LEN + 1] = {0};
    snprintf(suffix, FILE_NAME_LEN, "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    BPlusTree2Dot(pBPlusTree, dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    [[maybe_unused]] int ret = system(command.c_str()); 

}

// The address of a node is used as its unique name in the dot file
static const void *Id(const BPlusTreeNode *pNode) {
    return static_cast<const void *>(pNode);
}

// e.g., "30_60"
static std::string GetBPlusTreeNodeName(const BPlusTreeNode *pNode) {
    std::string nodeName;
    long lastIndex = (pNode->isLeaf) ? (pNode->nk) : (pNode->nk - 1);
    for (long i = 0; i <= lastIndex; i++) {
        if (pNode->keys[i] == UNUSED_SLOT_KEY_VALUE) {
            continue;
        }
        nodeName += std::to_string(pNode->keys[i]);
        if (i != lastIndex) {
            nodeName += "_";
        }
    }
    return nodeName;
}

static void PrintLeafNode(std::ofstream &dotFile, const BPlusTreeNode *pNode) {
    dotFile << "\"" << Id(pNode) << "\" [shape=box] [label=< ";

    dotFile << "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n";

    dotFile << "<tr> \n";
    dotFile << "<td width=\"30\" height=\"30\" bgcolor=\"white\"> key </td> \n";
    for (long i = 0; i <= pNode->nk; i++) {
        const char *color = "white";
        if (i == pNode->nk) {
            color = pNode->next ? "green" : "orange";
        }
        dotFile << "<td width=\"30\" height=\"30\" bgcolor=\"" << color << "\"> " << pNode->keys[i] << " </td> \n";
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << "<td width=\"30\" height=\"30\" bgcolor=\"white\"> value </td> \n";
    for (long i = 0; i <= pNode->nk; i++) {
        const char *color = "gray";
        if (i == pNode->nk) {
            color = pNode->next ? "green" : "orange";
        }
        dotFile << "<td width=\"30\" height=\"30\" bgcolor=\"" << color << "\"> " << pNode->pChildren[i].value << " </td> \n";
    }
    dotFile << "</tr> \n";    
    dotFile << "</table> \n";  
    dotFile << ">]\n";
}

static void PrintBPlusTreeNodeInDot(std::ofstream &dotFile, const BPlusTreeNode *pNode, bool displayVisited) {
    (void) displayVisited;
    if (pNode) {

        // edges
        for (long i = 0; i <= pNode->nk; i++) {
            if (!pNode->isLeaf && pNode->pChildren[i].child) {               
                dotFile << "\"" << Id(pNode) << "\" -> {\"" << Id(pNode->pChildren[i].child) << "\"} \n";
                PrintBPlusTreeNodeInDot(dotFile, pNode->pChildren[i].child, displayVisited);
            }
        }
#if 0        
        // linked list of leaf nodes
        if (pNode->isLeaf && pNode->next) {
            dotFile << "\"" << Id(pNode) << "\" -> {\"" << Id(pNode->next) << "\"} \n";
        }
#endif        
        // node
        if (pNode->isLeaf) {
            PrintLeafNode(dotFile, pNode);
        } else {
            dotFile << "\"" << Id(pNode) << "\" [label=\"" << GetBPlusTreeNodeName(pNode) << "\"]\n";
        }                
    }
}

/*
   Convert a BPlusTree to a dot file
 */
void BPlusTree2Dot(const BPlusTree *pBPlusTree, const std::string &filePath, const std::string &graphName, bool displayVisited) {

    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        
        dotFile << "digraph " << graphName << " {\n";

        PrintBPlusTreeNodeInDot(dotFile, pBPlusTree->root, displayVisited);
     
        dotFile << "}\n";
        // The file is closed automatically by the destructor of std::ofstream (RAII)
    }                
}
