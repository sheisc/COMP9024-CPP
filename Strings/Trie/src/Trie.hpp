#ifndef TRIE_HPP
#define TRIE_HPP

#include <array>
#include <memory>
#include <string>

using ValueType = std::string;
//using KeyType = std::string;

// from '0' to 'z'
// (from 48  to  122)
constexpr int ALPHABET_SIZE = 75;
constexpr char FIRST_CHAR = '0';

struct TrieNode;
// A Trie is owned through its root node; the kids are released recursively (RAII).
using Trie = std::unique_ptr<TrieNode>;

struct TrieNode {
    // Test whether it represents the last char in a key?
    bool wordEnd = false;
    // value for a key when wordEnd == true
    ValueType value;
    // from '0' to 'z' in ASCII table
    std::array<Trie, ALPHABET_SIZE> kids;
};

// create an empty Trie
Trie CreateTrie();

// free memory associated with Trie (not needed in C++: the destructor of std::unique_ptr does it)
void ReleaseTrie(Trie &t);


// insert a new item into a Trie
void TrieInsert(const Trie &t, const std::string &key, const ValueType &value);

// Search a key in a Trie
bool SearchKey(const Trie &t, const std::string &key, ValueType *pVal);

bool LongestPrefixMatch(const Trie &t, const std::string &key, ValueType *pVal);

// For visualizing the data structure
void Trie2Dot(const Trie &root, const std::string &filePath, const std::string &graphName);
void TrieGenOneImage(const Trie &root, const std::string &graphName, const std::string &fileName, long seqNo);

#endif
