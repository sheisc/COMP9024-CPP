#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <cassert>
#include "HashMap.hpp"

// keys
static const std::vector<std::string> words = {
    "ear", "apply", "ape", "apes", "earth",
    "east", "app", "ace", "early", "earl",
    "aces", "apple"
};

// values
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

    "the plural noun of the word ace",
    "a round fruit with firm, white flesh and a green, red, or yellow skin"
};

int main() {
    long count = 0;
    HashMap map;

    int n = static_cast<int>(words.size());
    assert(words.size() == meanings.size());

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    for (int i = 0; i < n; i++) {
        map.Put(words[i], meanings[i]);
        //
        map.GenOneImage("OurHashMap", "images/OurHashMap", count);
        count++;
    }

    // Demonstrate get and put
    HashMapKeyTy key = words[0];
    const HashMapValueTy *value = map.Get(key);
    if (value) {
        std::printf("\nThe meaning of \"%s\": %s\n", key.c_str(), value->c_str());
    }

    std::printf("\nUpdating the meaning of \"%s\"", key.c_str());
    if (value) {
        map.Put(key, "The sense organ for hearing");
    }

    value = map.Get(key);
    if (value) {
        std::printf("\nThe meaning of \"%s\": %s\n", key.c_str(), value->c_str());
    }

    key = "earl";
    std::printf("\nHashMapDelete(pMap, \"%s\")\n", key.c_str());
    map.Delete(key);

    map.GenOneImage("OurHashMap", "images/OurHashMap", count);
    count++;

    value = map.Get(key);
    if (!value) {
        std::printf("\nThe hash map does not contain the key \"%s\"\n\n", key.c_str());
    }

    for (int i = 0; i < n; i++) {
        value = map.Get(words[i]);
        if (!value) {
            std::printf("\t \"%s\" not found\n", words[i].c_str());
        } else {
            std::printf("\t %s: %s\n", words[i].c_str(), value->c_str());
        }
    }

    // the HashMap is released automatically by its destructor (ReleaseHashMap() in C)
    return 0;
}
