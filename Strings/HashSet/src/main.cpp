#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "HashSet.hpp"

// keys
static const std::vector<std::string> words = {
    "ear", "apply", "ape", "apes", "earth",
    "east", "app", "ace", "early", "earl",
    "aces", "apple"
};


int main() {
    long count = 0;
    HashSet set;

    int n = static_cast<int>(words.size());

    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    for (int i = 0; i < n; i++) {
        set.Insert(words[i]);
        set.GenOneImage("OurHashSet", "images/OurHashSet", count);
        count++;
    }

    HashSetKeyTy key = "earl";

    if (set.Contains(key)) {
        std::printf("\tThe HashSet contains \"%s\"\n", key.c_str());
    }

    set.Delete(key);
    set.GenOneImage("OurHashSet", "images/OurHashSet", count);
    count++;

    std::printf("After HashSetDelete(pSet, key)\n");
    if (!set.Contains(key)) {
        std::printf("\tHashSet doesn't contain \"%s\"\n", key.c_str());
    }

    // the HashSet is released automatically by its destructor (ReleaseHashSet() in C)
    return 0;
}
