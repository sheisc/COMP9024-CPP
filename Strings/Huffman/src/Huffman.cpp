#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include "Huffman.hpp"

//
constexpr long INTERNAL_NODE_CHARVAL = SIZE_OF_ALPHABET + 1;

//
constexpr long ILLEGAL_HUFFMAN_CODE = -1;

// when the text is "aaaa", only one kind of character
constexpr char SPECIAL_CASE_ENCODED_CHAR = '0';


static long imgCount = 0;

static void InitBinaryTreeNode(BiTreeNode *pNode,
                               long charValue,
                               long frequency,
                               const char *nodeName,
                               BiTreeNodePtr left,
                               BiTreeNodePtr right) {
    (void) nodeName;
    //
    *pNode = BiTreeNode{};

    pNode->value.charValue = charValue;
    pNode->value.frequency = frequency;
    pNode->leftChild = left;
    pNode->rightChild = right;
    // for visualizing the algorithm
    pNode->visited = false;
    pNode->isRoot = true;
    if (left) {
        left->isRoot = false;
    }

    if (right) {
        right->isRoot = false;
    }
}

const BiTreeNode *HuffmanInfo::GetHuffmanTree() const {
    long total = numOfInternalNodes + numOfLeaves;
    return &nodes[total - 1];
}

/*
    There are n elements in pNode[0 .. n-1],
    the first nSorted elements pNode[0 .. nSorted-1] are sorted.
 */

static void InsertionSort(BiTreeNode *pNode, long numOfSorted, long n) {
    for (long i = numOfSorted; i < n; i++) {
        BiTreeNode node = pNode[i];

        long j = i - 1;

        while (j >= 0 && pNode[j].value.frequency > node.value.frequency) {
            pNode[j + 1] = pNode[j];
            j = j - 1;
        }

        pNode[j + 1] = node;
    }
}

/*
    When the text is "aaaa",
    the root node of a Huffman tree is not a node with the INTERNAL_NODE_CHARVAL
 */

BiTreeNode *HuffmanInfo::BuildHuffmanTree() {
    long nodeCount = numOfLeaves;
    BiTreeNode *pNode = nodes.data();

    InsertionSort(pNode, 1, nodeCount);
    while (nodeCount > 1) {
        GenOneImage("Huffman", "images/Huffman", imgCount, "");
        imgCount++;

        long sum = pNode[0].value.frequency + pNode[1].value.frequency;
        // pNode[nodeCount] is used as an internal node
        InitBinaryTreeNode(pNode + nodeCount, INTERNAL_NODE_CHARVAL, sum, nullptr, pNode, pNode+1);
        // skip the first two nodes
        pNode += 2;
        // Two leaf nodes removed, but one internal node added
        nodeCount--;
        //
        n++;

        GenOneImage("Huffman", "images/Huffman", imgCount, "");
        imgCount++;

        // The first (nodeCount-1) elements are sorted
        InsertionSort(pNode, nodeCount-1, nodeCount);
    }

    GenOneImage("Huffman", "images/Huffman", imgCount, "");
    imgCount++;

    return pNode;
}

static bool IsLeafNode(const BiTreeNode *root) {
    if (root) {
        return !root->leftChild && !root->rightChild;
    } else {
        return false;
    }
}


static void GenerateConvertTable(const BiTreeNode *root, std::string &trace, std::vector<std::string> &convertTable) {
    if (root) {
        if (!root->leftChild && !root->rightChild) {
            // leaf node
            long charVal = root->value.charValue;
            convertTable[charVal] = trace;
            //std::printf("\'%c\': %s\n", (char) charVal, convertTable[charVal].c_str());
        } else {
            trace.push_back('0');
            GenerateConvertTable(root->leftChild, trace, convertTable);
            trace.pop_back();

            trace.push_back('1');
            GenerateConvertTable(root->rightChild, trace, convertTable);
            trace.pop_back();
        }
    }
}

/*
    Assume encodedStr is legal.
    encodedStr is a reference to a pointer, so that we can advance it (char ** in C).
 */
long HuffmanInfo::DecodeOneChar(const BiTreeNode *root, const char *&encodedStr) const {
    assert(root);
    // Special case: "aaaa"
    if (numOfLeaves == 1) {
        if (*encodedStr == SPECIAL_CASE_ENCODED_CHAR) {
            encodedStr++;
            return static_cast<unsigned char>(root->value.charValue);
        } else {
            return ILLEGAL_HUFFMAN_CODE;
        }
    }
    const BiTreeNode *curNode = root;
    char ch;
    while (!IsLeafNode(curNode) && ((ch = *encodedStr) != 0)) {
        if (ch == '0') {
            curNode = curNode->leftChild;
        } else {
            assert(ch == '1');
            curNode = curNode->rightChild;
        }
        // points to the next encoded char
        encodedStr++;
    }
    if (IsLeafNode(curNode)) {
        return static_cast<unsigned char>(curNode->value.charValue);
    } else {
        return ILLEGAL_HUFFMAN_CODE;
    }
}

std::string HuffmanInfo::HuffmanDecode(const std::string &encoded) const {
    assert(encoded.size() > 0);
    const char *encodedStr = encoded.c_str();
    std::string decodedStr;

    const BiTreeNode *root = GetHuffmanTree();
    while (*encodedStr) {
        long ch = DecodeOneChar(root, encodedStr);
        if (ch != ILLEGAL_HUFFMAN_CODE) {
            decodedStr.push_back(static_cast<char>(ch));
        } else {
            break;
        }
    }
    return decodedStr;
}


std::string HuffmanInfo::HuffmanEncode(const std::string &text) const {
    assert(text.size() > 0);
    std::string encodedStr;

    for (char ch : text) {
        long val = static_cast<unsigned char>(ch);
        encodedStr += convertTable[val];
    }
    return encodedStr;
}

void HuffmanInfo::PrintConvertTable() const {
    for (long charValue = 0; charValue < SIZE_OF_ALPHABET; charValue++) {
        if (!convertTable[charValue].empty()) {
            std::printf("\'%c\': %s\n", static_cast<char>(charValue), convertTable[charValue].c_str());
        }
    }
}

HuffmanInfo::HuffmanInfo(const std::string &text): convertTable(SIZE_OF_ALPHABET) {
    long len = static_cast<long>(text.size());
    assert(len > 0);

    std::vector<long> frequencies(SIZE_OF_ALPHABET, 0);

    for (long i = 0; i < len; i++) {
        long val = static_cast<unsigned char>(text[i]);
        if (frequencies[val] == 0) {
            numOfLeaves++;
        }
        frequencies[val]++;
    }

    numOfInternalNodes = numOfLeaves - 1;
    nodes.resize(numOfLeaves + numOfInternalNodes);
    n = numOfLeaves;

    // Init the leaf nodes
    long k = 0;
    for (long charValue = 0; charValue < SIZE_OF_ALPHABET; charValue++) {
        if (frequencies[charValue] > 0) {
            InitBinaryTreeNode(&nodes[k], charValue, frequencies[charValue], nullptr, nullptr, nullptr);
            k++;
        }
    }

    BuildHuffmanTree();
    const BiTreeNode *root = GetHuffmanTree();

    std::string trace;

    GenerateConvertTable(root, trace, convertTable);
    // When the text is like "aaaa", only one kind of character in the text
    if (numOfLeaves == 1) {
        convertTable[static_cast<unsigned char>(text[0])] = std::string(1, SPECIAL_CASE_ENCODED_CHAR);
    }
    PrintConvertTable();
}

///////////////////  For visualizing the algorithm //////////////////////////////////////////////////


void HuffmanInfo::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                              const std::string &comments) const {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    HuffmanInfo2Dot(dotFileName, graphName, 1, comments);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());

}

static long hiddenNodeId;

static void PrintBinaryTreeInDot(std::ofstream &dotFile, const BiTreeNode *root) {

    if (root) {
        const void *self = root;
        // node
        if (root->value.charValue != INTERNAL_NODE_CHARVAL) {
            dotFile << "\"" << self << "\"  [label=\"\'" << static_cast<char>(root->value.charValue)
                    << "\'_" << root->value.frequency << "\"] \n";
        } else {
            dotFile << "\"" << self << "\"  [label=\"" << root->value.frequency << "\"] \n";
        }

        if (!root->leftChild && !root->rightChild) {
            return;
        }
        // left edge
        if (root->leftChild) {
            dotFile << "\"" << self << "\" -> {\"" << static_cast<const void *>(root->leftChild) << "\"} [label=\"0\"]\n";
        } else {
            hiddenNodeId++;
            const void *hidden = reinterpret_cast<const void *>(hiddenNodeId);
            dotFile << "\"" << self << "\" -> {\"" << hidden << "\"} [label=\"0\"] [style=invis]\n";
            dotFile << "\"" << hidden << "\" [style=invis]\n";
        }
        // right edge
        if (root->rightChild) {
            dotFile << "\"" << self << "\" -> {\"" << static_cast<const void *>(root->rightChild) << "\"} [label=\"1\"]\n";
        } else {
            hiddenNodeId++;
            const void *hidden = reinterpret_cast<const void *>(hiddenNodeId);
            dotFile << "\"" << self << "\" -> {\"" << hidden << "\"} [label=\"1\"] [style=invis]\n";
            dotFile << "\"" << hidden << "\" [style=invis]\n";
        }

        PrintBinaryTreeInDot(dotFile, root->leftChild);
        PrintBinaryTreeInDot(dotFile, root->rightChild);
    }
}

void HuffmanInfo::HuffmanInfo2Dot(const std::string &filePath,
                                  const std::string &graphName,
                                  int displayVisited,
                                  const std::string &comments) const {
    (void) displayVisited;
    (void) comments;
    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        dotFile << "digraph " << graphName << " {\n";

        for (long i = 0; i < n; i++) {
            if (nodes[i].isRoot) {
                PrintBinaryTreeInDot(dotFile, &nodes[i]);
            }
        }

        dotFile << "}\n";
    }
}
