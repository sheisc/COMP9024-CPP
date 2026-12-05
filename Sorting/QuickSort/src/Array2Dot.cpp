#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include "Array2Dot.hpp"

static constexpr long ROWS = 1;


////////////////////////////// Array2Dot (for visualizing the algorithm) ///////////////////////////////////////
/*
    For the n elements arr[0],  ...,  arr[n-1]:

    Highlight the elements arr[left], arr[left+1], ..., arr[right]

    Highlight a special element arr[index]
 */
static void PrintHtmlTable(std::ofstream &dotFile, const ArrayElementTy *arr, long n, long left, long right, long index) {
    dotFile << "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n";
    for (long r = 0; r < ROWS; r++) {
        dotFile << "<tr> \n";
        for (long c = 0; c < n; c++) {
            const char *color = "white";
            if (c == index) {
                color = "green";
            } else if (c >= left && c <= right) {
                color = "yellow";
            }
            dotFile << "<td width=\"80\" height=\"80\" bgcolor=\"" << color << "\">["
                    << c << "]=" << static_cast<long>(arr[c]) << "</td> \n";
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
               const ArrayElementTy *arr, long n, long left, long right, long index) {
    // RAII: the file is closed automatically when dotFile goes out of scope
    std::ofstream dotFile(filePath);

    if (dotFile) {
        dotFile << "digraph " << graphName << " { \n";
        dotFile << "Array [shape=none, margin=0, label=< \n";

        PrintHtmlTable(dotFile, arr, n, left, right, index);

        dotFile << "  >]; \n";
        dotFile << "} \n";
    }
}


void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const ArrayElementTy *arr, long n, long left, long right, long index) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Array2Dot(dotFileName, graphName, arr, n, left, right, index);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
