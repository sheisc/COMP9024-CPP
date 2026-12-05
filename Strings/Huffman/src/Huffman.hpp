#ifndef HUFFMAN_HPP
#define HUFFMAN_HPP

#include <iosfwd>
#include <string>
#include <vector>

// ASCII table
constexpr long SIZE_OF_ALPHABET = 256;

struct NodeValue {
    // e.g, "9000", "Node A", "Node B"
    //char name[MAX_ID_LEN + 1];
    // value of an integer, e.g., 2024
    long frequency = 0;
    //
    long charValue = 0;
};

struct BiTreeNode {
    /*
     The value of a binary tree node:

     1. an integer for representing the node's value (e.g., 300),

     2. a C string for representing its node name
     */
    NodeValue value;
    // left subtree (non-owning: all nodes live in HuffmanInfo::nodes)
    BiTreeNode *leftChild = nullptr;
    // right subtree (non-owning)
    BiTreeNode *rightChild = nullptr;
    // whether this node has been visited
    bool visited = false;
    // Whether it is a root node
    bool isRoot = false;
};

using BiTreeNodePtr = BiTreeNode *;

class HuffmanInfo {
public:
    // CreateHuffmanInfoFromText()
    explicit HuffmanInfo(const std::string &text);
    // ReleaseHuffmanInfo(): all the nodes are released automatically (RAII)

    // The heap space of the returned std::string is managed automatically.
    std::string HuffmanEncode(const std::string &text) const;

    // The heap space of the returned std::string is managed automatically.
    std::string HuffmanDecode(const std::string &encodedStr) const;

    void HuffmanInfo2Dot(const std::string &filePath,
                         const std::string &graphName,
                         int displayVisited,
                         const std::string &comments) const;

    // Based on HuffmanInfo2Dot()
    void GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                     const std::string &comments) const;

private:
    const BiTreeNode *GetHuffmanTree() const;
    BiTreeNode *BuildHuffmanTree();
    long DecodeOneChar(const BiTreeNode *root, const char *&encodedStr) const;
    void PrintConvertTable() const;

    /*
        Huffman tree is a full binary tree, with (numOfLeaves + numOfInternalNodes) nodes

        nodes is an array of binary tree nodes (its size never changes after construction,
        so the pointers between nodes remain valid).
     */
    std::vector<BiTreeNode> nodes;
    // the number of leaves
    long numOfLeaves = 0;
    // the number of internal nodes
    long numOfInternalNodes = 0;
    // current number of nodes, for visualizing the algorithm
    long n = 0;
    /*
        For a charater with the value charVal,

        convertTable[charVal] is its string representation in Huffman encoding.
     */
    std::vector<std::string> convertTable;
};

#endif
