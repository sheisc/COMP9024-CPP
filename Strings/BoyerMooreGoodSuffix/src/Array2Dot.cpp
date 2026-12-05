#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include "Array2Dot.hpp"
#include "BoyerMoore.hpp"


////////////////////////////// Array2Dot (for visualizing the algorithm) ///////////////////////////////////////
static void PrintHtmlTable(std::ofstream &dotFile,
                           const std::vector<long> &shiftTable, const std::vector<long> &longestBP,
                           const std::string &pattern, long m, const std::string &text, long n,
                           long indexPat, long startTxt) {
    const std::string td = "<td width=\"30\" height=\"30\" bgcolor=\"";
    const std::string tdNoBorder = "<td border=\"0\" width=\"30\" height=\"30\" bgcolor=\"white\"> </td> \n";

    dotFile << "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n";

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
    dotFile << td << "white\">text[i+j]</td> \n";
    for (long i = 0; i < n; i++) {
        if (indexPat < 0) {
            if (i < startTxt || i >= startTxt + m) {
                dotFile << td << "white\">" << text[i] << "</td> \n";
            } else {
                dotFile << td << "yellow\">" << text[i] << "</td> \n";
            }
        } else {
            if (i < startTxt + indexPat || i >= startTxt + m) {
                dotFile << td << "white\">" << text[i] << "</td> \n";
            } else if (i == startTxt + indexPat) {
                dotFile << td << "green\">" << text[i] << "</td> \n";
            } else {
                dotFile << td << "yellow\">" << text[i] << "</td> \n";
            }
        }
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << td << "white\">i=" << startTxt << ", j=" << indexPat << "</td> \n";
    dotFile << "</tr> \n";

    // pattern
    dotFile << "<tr> \n";
    dotFile << td << "white\">pattern[j]</td> \n";
    for (long i = 0; i < n;) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
            i++;
        } else {
            for (long j = 0; j < m; j++) {
                if (j < indexPat) {
                    dotFile << td << "white\">" << pattern[j] << "</td> \n";
                } else if (j == indexPat) {
                    dotFile << td << "green\">" << pattern[j] << "</td> \n";
                } else {
                    dotFile << td << "yellow\">" << pattern[j] << "</td> \n";
                }
            }
            i += m;
            break;
        }
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << td << "white\">index j</td> \n";
    for (long i = 0; i < n; i++) {
        if (i < startTxt || i >= startTxt + m) {
            dotFile << tdNoBorder;
        } else {
            dotFile << td << "white\">" << (i - startTxt) << "</td> \n";
        }
    }
    dotFile << "</tr> \n";

    // shiftTable
    dotFile << "<tr> \n";
    dotFile << td << "gray\">shiftTable[]</td> \n";
    for (long i = 0; i < n; ) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
            i++;
        } else {
            for (long j = 0; j <= m; j++) {
                dotFile << td << "gray\"> " << shiftTable[j] << " </td> \n";
            }
            break;
        }
    }
    dotFile << "</tr> \n";

    dotFile << "<tr> \n";
    dotFile << td << "gray\">index</td> \n";
    for (long i = 0; i < n; ) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
            i++;
        } else {
            for (long j = 0; j <= m; j++) {
                dotFile << td << "gray\"> " << j << " </td> \n";
            }
            break;
        }
    }
    dotFile << "</tr> \n";

    // longestBP
    dotFile << "<tr> \n";
    dotFile << td << "gray\">longestBP[]</td> \n";
    for (long i = 0; i < n; ) {
        if (i < startTxt) {
            dotFile << tdNoBorder;
            i++;
        } else {
            //for (long j = 0; j <= m; j++) {
            for (long j = 0; j < m; j++) {
                dotFile << td << "gray\"> " << longestBP[j] << " </td> \n";
            }
            break;
        }
    }
    dotFile << "</tr> \n";

    dotFile << "</table> \n";
}

/*
    Dot Files
 */
void Array2Dot(const std::string &filePath, const std::string &graphName,
               const std::vector<long> &shiftTable, const std::vector<long> &longestBP,
               const std::string &pattern, long m, const std::string &text, long n,
               long indexPat, long startTxt) {
    std::ofstream dotFile(filePath);

    if (dotFile) {
        dotFile << "digraph " << graphName << " { \n";
        dotFile << "Array [shape=none, margin=0, label=< \n";

        PrintHtmlTable(dotFile,
                       shiftTable, longestBP, pattern, m, text, n,
                       indexPat, startTxt);

        dotFile << "  >]; \n";
        dotFile << "} \n";
        // the file is closed automatically (RAII) when dotFile goes out of scope
    }
}


void ArrayGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo,
                      const std::vector<long> &shiftTable, const std::vector<long> &longestBP,
                      const std::string &pattern, long m, const std::string &text, long n,
                      long indexPat, long startTxt) {
    char seq[32] = {0};
    std::snprintf(seq, sizeof(seq), "_%04ld", seqNo);

    std::string dotFileName = fileName + seq + ".dot";
    std::string pngFileName = fileName + seq + ".png";

    Array2Dot(dotFileName, graphName,
              shiftTable, longestBP, pattern, m, text, n,
              indexPat, startTxt);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
