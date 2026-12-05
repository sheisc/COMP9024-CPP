#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "Trie.hpp"

static long imgCount = 1;

static const std::vector<std::string> words = { "ear", "apply", "ape", "apes", "earth",
                                                "east", "app",  "ace", "early", "earl",
                                                "aces" };

// The meaning of each word
static const std::vector<std::string> meanings = {
    "the sense organ for hearing",
    "put into service",
    "a large primate that lacks a tail",
    "the plural noun of the word ape",
    "the planet on which we live",

    "the eastern part of the world",
    "an application, especially as downloaded by a user to a mobile device",
    "a playing card with a single spot on it",
    "happening or done before the usual or expected time",
    "a British nobleman",

    "the plural noun of the word ace"
};

void TestDictionary() {
    Trie t = CreateTrie();

    int n = static_cast<int>(words.size());
    for (int i = 0; i < n; i++) {
        TrieInsert(t, words[i], meanings[i]);
        TrieGenOneImage(t, "TrieInsert", "images/TrieInsert", imgCount);
        imgCount++;
    }

    std::printf("Our dictionary contains the following items:\n\n");
    ValueType value;
    for (int i = 0; i < n; i++) {
        if (SearchKey(t, words[i], &value)) {
            std::printf("%s\n\t%s\n", words[i].c_str(), value.c_str());
        }
    }
    std::printf("\n");

    std::string newWord = "nullpointer";
    if (!SearchKey(t, newWord, &value)) {
        std::printf("Our dictionary does not contain the word \"%s\"\n\n", newWord.c_str());
    } else {
        std::printf("%s\n\t%s\n", newWord.c_str(), value.c_str());
    }
    ReleaseTrie(t);
}

/*
    IP Address Lookup Using Trie

    ------------------------------------------------------
        IP Address (binary)        Action
    ------------------------------------------------------
        1xxxxxxx                   Block
        0xxxxxxx                   Forward
        1111xxxx                   Block and alarm
        000xxxxx                   Forward and alarm
    ------------------------------------------------------
 */

static const std::vector<std::string> ipPrefix = { "1", "0", "1111", "000"};

static const std::vector<std::string> actions = {"Block", "Forward", "Block and alarm", "Forward and alarm"};

void TestLongestPrefixMatch() {
    Trie t = CreateTrie();
    int n = static_cast<int>(ipPrefix.size());
    for (int i = 0; i < n; i++) {
        TrieInsert(t, ipPrefix[i], actions[i]);
        TrieGenOneImage(t, "TrieInsert", "images/TrieInsert", imgCount);
        imgCount++;
    }
    // To be simple, only 8 bits are used here, rather than 32 bits in IPv4
    const std::vector<std::string> ipAddrs = {"10000011", "00111111", "11110100", "11111000", "00011111"};
    ValueType value;
    for (const std::string &ipAddr : ipAddrs) {
        if (LongestPrefixMatch(t, ipAddr, &value)) {
            std::printf("%s ---> %s\n", ipAddr.c_str(), value.c_str());
        } else {
            std::printf("%s ---> NO Action Specified\n", ipAddr.c_str());
        }
    }
    // ReleaseTrie(t) is optional here: t is released automatically when it goes out of scope
    ReleaseTrie(t);
}


int main() {

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    TestDictionary();
    TestLongestPrefixMatch();
    return 0;
}
