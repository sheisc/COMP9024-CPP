#include <cstdio>
#include <cstdlib>
#include <string>
#include "Huffman.hpp"


int main() {
    // create a sub-directory 'images' (if it is not present) in the current directory
    std::system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    std::system("rm -f images/*.dot images/*.png");

    std::string text = "Data Structures";
    std::printf("Original text: %s\n", text.c_str());

    HuffmanInfo huffmanInfo(text);
    std::string encodedText = huffmanInfo.HuffmanEncode(text);
    std::printf("Encoded: %s\n", encodedText.c_str());

    std::string decodedText = huffmanInfo.HuffmanDecode(encodedText);
    std::printf("Decoded: %s\n", decodedText.c_str());

    // encodedText, decodedText and huffmanInfo are released automatically (RAII)
    return 0;
}
