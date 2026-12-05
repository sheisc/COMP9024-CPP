#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include "Trie.hpp"


////////////////////////////////////   Trie //////////////////////////////////////////////////

/*
    In C, ReleaseTrie() releases the kids recursively and then the node itself.
    In C++, resetting the std::unique_ptr does the same thing (each TrieNode's
    std::array of std::unique_ptr kids and its std::string value are destroyed automatically).
 */
void ReleaseTrie(Trie &t) {
    t.reset();
}

/*
    Create a Trie node
 */
static Trie CreateTrieNode() {
    Trie pNode = std::make_unique<TrieNode>();
    assert(pNode != nullptr);
    pNode->wordEnd = false;
    // pNode->value is an empty string; all the kids are nullptr
    return pNode;
}

#if 0
/*
    Recursive version (in C, an empty Trie is a NULL pointer)
 */
Trie TrieInsert(Trie t, char *key, ValueType value) {
    if (t == NULL) {
        t = CreateTrieNode();
    }
    if (key[0] == '\0') {
        t->wordEnd = 1;
        t->value = CopyValue(value);
    } else {
        int i = key[0] - FIRST_CHAR;
        assert((i >= 0) && (i < ALPHABET_SIZE));
        t->kids[i] = TrieInsert(t->kids[i], key+1, value);
    }
    return t;
}
#endif

Trie CreateTrie() {
    // Create a trie node, representing the special string prefix "", an empty string
    return CreateTrieNode();
}

/*
    Insert
 */
void TrieInsert(const Trie &t, const std::string &key, const ValueType &value) {
    assert(t);
    TrieNode *curNode = t.get();
    const char *ptr = key.c_str();
    /*
        ptr ---> "ear"

        "ear" can be seen as:

                "" + "a" + "b" + "c"

        We use four nodes to represent "ear" in a Trie.
     */
    while (true) {
        if (*ptr) {
            int i = *ptr - FIRST_CHAR;
            assert((i >= 0) && (i < ALPHABET_SIZE));
            if (curNode->kids[i] == nullptr) {
                curNode->kids[i] = CreateTrieNode();
            }
            curNode = curNode->kids[i].get();
            ptr++;
        } else { // the end of the string
            curNode->wordEnd = true;
            curNode->value = value;
            break;
        }
    }
}

/*
   SearchKey() returns true when it finds the key in the Trie.
           It will also stores the value in *pVal.

   SearchKey() returns false when the key doesn't exist.
 */
bool SearchKey(const Trie &t, const std::string &key, ValueType *pVal) {
    // if (t == nullptr) {
    //     return false;
    // }

    assert(t);
    const TrieNode *curNode = t.get();
    const char *ptr = key.c_str();
    //
    while (*ptr) {
        int i = *ptr - FIRST_CHAR;
        assert((i >= 0) && (i < ALPHABET_SIZE));
        if (curNode->kids[i] == nullptr) {
            return false;
        }
        curNode = curNode->kids[i].get();
        ptr++;
    }
    //
    if (curNode->wordEnd) {
        if (pVal) {
            *pVal = curNode->value;
        }
        return true;
    } else {
        return false;
    }
}

/*
   LongestPrefixMatch() returns true when it finds the longest prefix match in the Trie.
           It will also stores the value in *pVal.

   LongestPrefixMatch() returns false when the key doesn't exist.
 */
bool LongestPrefixMatch(const Trie &t, const std::string &key, ValueType *pVal) {
    // if (t == nullptr) {
    //     return false;
    // }
    assert(t);
    const TrieNode *curNode = t.get();
    const char *ptr = key.c_str();

    const ValueType *valueFound = nullptr;
    if (t->wordEnd) {
        valueFound = &t->value;
    }
    // Try to find the longest prefix match
    while (*ptr) {
        int i = *ptr - FIRST_CHAR;
        assert((i >= 0) && (i < ALPHABET_SIZE));
        //
        if (curNode->kids[i] == nullptr) {
            break;
        } else if (curNode->kids[i]->wordEnd) {
            valueFound = &curNode->kids[i]->value;
        }
        curNode = curNode->kids[i].get();
        ptr++;
    }
    //
    if (valueFound) {
        if (pVal) {
            *pVal = *valueFound;
        }
        return true;
    } else {
        return false;
    }
}

//////////////////////////// Trie2Dot ////////////////////////////////////////

void TrieGenOneImage(const Trie &root, const std::string &graphName, const std::string &fileName, long seqNo) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Trie2Dot(root, dotFileName, graphName);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}

static void PrintOneNode(std::ofstream &dotFile, const TrieNode *curNode, char ch) {
    const char *wordEndStr = "";
    if (curNode->wordEnd) {
        wordEndStr = "[color=red]";
    }
    //
    dotFile << "\"" << static_cast<const void *>(curNode) << "\" [label=\"" << ch << "\"] " << wordEndStr << "\n";
}

static void PrintTrieInDot(std::ofstream &dotFile, const TrieNode *curNode, const TrieNode *parent) {

    if (curNode) {
        if (parent == nullptr) {
            PrintOneNode(dotFile, curNode, ' ');
        }
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            if (curNode->kids[i]) {
                const TrieNode *kid = curNode->kids[i].get();
                PrintOneNode(dotFile, kid, static_cast<char>(FIRST_CHAR + i));
                // Print one edge
                dotFile << "\"" << static_cast<const void *>(curNode) << "\" -> {\""
                        << static_cast<const void *>(kid) << "\"}\n";
                PrintTrieInDot(dotFile, kid, curNode);
            }
        }
    }
}

/*
    digraph TrieInsert {
    "0x587a961a42a0" -> {"0x587a961a4390"}
    "0x587a961a4390" -> {"0x587a961a4480"}
    "0x587a961a4480" -> {"0x587a961a4570"}
    ...
    "0x587a961a4570" [label="r"] [color=red]
    }
 */
void Trie2Dot(const Trie &root, const std::string &filePath, const std::string &graphName) {

    std::ofstream dotFile(filePath);
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        dotFile << "digraph " << graphName << " {\n";

        PrintTrieInDot(dotFile, root.get(), nullptr);
        dotFile << "}\n";
    }
}
