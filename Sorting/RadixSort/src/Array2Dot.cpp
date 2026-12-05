#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include "Array2Dot.hpp"
#include "RadixSort.hpp"


////////////////////////////// Array2Dot (for visualizing the algorithm) ///////////////////////////////////////

static void PrintHtmlTable(std::ofstream &dotFile, const RadixInfo &radixInfo) {
    dotFile << "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n";
    for (long r = 0; r < DEFAULT_RADIX; r++) {      
        dotFile << "<tr> \n";
        // radix
        dotFile << "<td width=\"50\" height=\"50\" bgcolor=\"green\">r=" << r << "</td> \n";
        // put elements with the same radix in the same row
        for (ArrayElementTy val : radixInfo.arr[r].elements) {
            dotFile << "<td width=\"50\" height=\"50\" bgcolor=\"white\">" << static_cast<long>(val) << "</td> \n";
        }
        dotFile << "</tr> \n";
    }
    dotFile << "</table> \n";
}

/*
    Dot Files
 */
void Array2Dot(const std::string &filePath,
               const std::string &graphName,
               const RadixInfo &radixInfo) {
    // RAII: the file is closed automatically when dotFile goes out of scope
    std::ofstream dotFile(filePath);

    if (dotFile) {
        dotFile << "digraph " << graphName << " { \n";
        dotFile << "Array [shape=none, margin=0, label=< \n";

        PrintHtmlTable(dotFile, radixInfo);

        dotFile << "  >]; \n";
        dotFile << "} \n";
    }
}


void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const RadixInfo &radixInfo) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Array2Dot(dotFileName, graphName, radixInfo);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
