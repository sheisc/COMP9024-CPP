#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include "Array2Dot.hpp"

constexpr int ROWS = 1;

////////////////////////////// Array2Dot (for visualizing the algorithm) ///////////////////////////////////////
static void PrintHtmlTable(std::ofstream &dotFile,
                           const std::vector<long> &lppsArr, const std::string &pattern, long m,
                           const std::string &text, long n,
                           long indexPat, long indexTxt) {
    const std::string td = "<td width=\"30\" height=\"30\" bgcolor=\"";
    const std::string tdNoBorder = "<td border=\"0\" width=\"30\" height=\"30\" bgcolor=\"white\"> </td> \n";
    (void) ROWS;

    dotFile << "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n";

    long startTxt = indexTxt - indexPat;

    dotFile << "<tr> \n";
    dotFile << td << "white\">m=" << m << ", n=" << n << "</td> \n";
    dotFile << "</tr> \n";

    // text
    dotFile << "<tr> \n";
    dotFile << td << "white\">index i</td> \n";
    for (long i = 0; i < n; i++) {
        dotFile << td << "white\">" << i << "</td> \n";
    }
    dotFile << "</tr> \n";
    dotFile << "<tr> \n";
    dotFile << td << "white\">text[" << indexTxt << "]</td> \n";
    for (long i = 0; i < n; i++) {
        if (i >= startTxt && i < indexTxt) {
            dotFile << td << "yellow\">" << text[i] << "</td> \n";
        } else if (i == indexTxt && indexPat != m) {
            dotFile << td << "green\">" << text[i] << "</td> \n";
        } else {
            dotFile << td << "white\">" << text[i] << "</td> \n";
        }
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << td << "white\">i=" << indexTxt << ", j=" << indexPat << "</td> \n";
    dotFile << "</tr> \n";

    // pattern
    dotFile << "<tr> \n";
    dotFile << td << "white\">pattern[" << indexPat << "]</td> \n";

    long len = n;
    if (startTxt + m  > n) {
        len = startTxt + m;
    }

    for (long i = 0; i < len; i++) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
        } else if (i - startTxt < m) {
            if (i >= startTxt && i < indexTxt) {
                dotFile << td << "yellow\">" << pattern[i-startTxt] << "</td> \n";
            } else if (i == indexTxt) {
                dotFile << td << "green\">" << pattern[i-startTxt] << "</td> \n";
            } else if (i - startTxt < m) {
                dotFile << td << "white\">" << pattern[i-startTxt] << "</td> \n";
            }
        } else {
            dotFile << tdNoBorder;
        }
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << td << "white\">index j</td> \n";
    for (long i = 0; i < len; i++) {
        if (i < startTxt || i >= startTxt + m) {
            dotFile << tdNoBorder;
        } else {
            dotFile << td << "white\">" << (i - startTxt) << "</td> \n";
        }
    }
    dotFile << "</tr> \n";

    // lppsArr
    dotFile << "<tr> \n";
    dotFile << td << "gray\"> lppsArr </td> \n";
    for (long i = 0; i < len; i++) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
        } else if (i - startTxt < m) {
            dotFile << td << "gray\">" << lppsArr[i-startTxt] << "</td> \n";
        } else {
            dotFile << "<td  border=\"0\"  width=\"30\" height=\"30\" bgcolor=\"white\"> </td> \n";
        }
    }

    dotFile << "</tr> \n";

    dotFile << "</table> \n";
}

/*
    Dot Files
 */
void Array2Dot(const std::string &filePath, const std::string &graphName,
               const std::vector<long> &lppsArr, const std::string &pattern, long m,
               const std::string &text, long n,
               long indexPat, long indexTxt) {
    std::ofstream dotFile(filePath);

    if (dotFile) {
        dotFile << "digraph " << graphName << " { \n";
        dotFile << "Array [shape=none, margin=0, label=< \n";

        PrintHtmlTable(dotFile,
                       lppsArr, pattern, m, text, n,
                       indexPat, indexTxt);

        dotFile << "  >]; \n";
        dotFile << "} \n";
        // the file is closed automatically (RAII) when dotFile goes out of scope
    }
}


void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const std::vector<long> &lppsArr, const std::string &pattern, long m,
                      const std::string &text, long n,
                      long indexPat, long indexTxt) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Array2Dot(dotFileName, graphName,
              lppsArr, pattern, m, text, n,
              indexPat, indexTxt);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
