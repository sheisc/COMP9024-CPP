#include <cstdlib>
#include <string>
#include "BoyerMoore.hpp"


int main() {
    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");


    std::string text = "acaadaaaababaaba";
    std::string pattern = "aaba";
    BoyerMooreGoodSuffix(pattern, text);

    text = "aaaabaaaa";
    pattern = "aaa";
    BoyerMooreGoodSuffix(pattern, text);


    BoyerMooreGoodSuffix("aabaabaab", "aaaabaaaabaabaabaa");

    BoyerMooreGoodSuffix("caba", "ddcabacc");

    return 0;
}
