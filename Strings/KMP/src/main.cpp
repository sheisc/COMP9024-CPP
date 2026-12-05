#include <cstdlib>
#include <string>
#include "KMP.hpp"


int main() {
    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    std::string text = "acaadaaaababaaba";
    std::string pattern = "aaba";
    KMPSearch(pattern, text);

    KMPSearch("aaa", "aaaabaaaa");

    KMPSearch("aabaabaab", "aaaabaaaabaabaabaa");

    KMPSearch("caba", "ddcabacc");

    return 0;
}
