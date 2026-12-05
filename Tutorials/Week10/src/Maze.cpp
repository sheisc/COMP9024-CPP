#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system()
#include <string>
#include "Maze.hpp"
#include "Stack.hpp"


constexpr int ROWS = 10;
constexpr int COLS = 10;

// The state of a position in the maze:
//      NOT_VISITED -> TO_RIGHT -> TO_DOWN -> TO_LEFT -> TO_UP -> FINISHED
//
// (A plain enum is used here, as the states are also bit flags combined with '|' and '&'.)
enum PositionState : unsigned {
    // This position has not been visited yet
    NOT_VISITED = 0,
    // go to visit the adjacent rightward position
    TO_RIGHT = 1,
    // go to visit the adjacent downward position
    TO_DOWN = 2,
    // go to visit the adjacent leftward position
    TO_LEFT = 4,
    // go to visit the adjacent upward position
    TO_UP = 8,
    // We have explored all four directions of the current position,
    FINISHED = 0x0F,

};

// Command line

// see https://en.wikipedia.org/wiki/Arrows_(Unicode_block)
static const char *rightArrowUnicodeStr = "\u2192";
static const char *downArrowUnicodeStr = "\u2193";
static const char *leftArrowUnicodeStr = "\u2190";
static const char *upArrowUnicodeStr = "\u2191";

// https://www.fileformat.info/info/unicode/char/1f5fc/index.htm
static const char *towerUnicodeStr = "\U0001F5FC";

// Html
// see https://en.wikipedia.org/wiki/Arrows_(Unicode_block)
static const char *rightArrowHtml = "&#x2192;";
static const char *downArrowHtml = "&#x2193;";
static const char *leftArrowHtml = "&#x2190;";
static const char *upArrowHtml = "&#x2191;";

// https://www.fileformat.info/info/unicode/char/1f5fc/index.htm
static const char *towerHtml = "&#128508;";


// The information about a position in the maze
struct PositionInfo {
    // blocked:  1
    // not blocked: 0,
    int blocked;

    /////////// used when exploring the maze ///////
    // which row
    int r;
    // which col
    int c;
    // the state of the current position
    PositionState state;
    // points to a unicode string, e.g., upArrowUnicodeStr
    const char *dirStr;
    const char *dirStrHtml;
};

static const int map[ROWS][COLS] = {
    {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 1, 1, 1, 1, 1},
    {1, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 1, 0, 0, 1, 0, 0},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 0},
    {1, 0, 0, 0, 0, 0, 1, 1, 1, 0},
    {1, 1, 1, 1, 0, 0, 1, 0, 1, 0},
};

static PositionInfo maze[ROWS][COLS];


static PositionInfo *pStartPos = &maze[1][0];

// For PrintMaze()
static int cnt = 0;

static void InitMaze() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            maze[r][c].blocked = map[r][c];
            maze[r][c].r = r;
            maze[r][c].c = c;
            maze[r][c].state = NOT_VISITED;
            maze[r][c].dirStr = nullptr;
            maze[r][c].dirStrHtml = nullptr;
        }
    }
    cnt = 0;
}

static bool IsLegalPosition(int r, int c) {
    return (r >= 0) && (r < ROWS) && (c >= 0) && (c < COLS);
}

static bool IsExitPosition(int r, int c) {
    if (IsLegalPosition(r, c)) {
        return (r == ROWS - 2) && (c == COLS - 1);
    } else {
        return false;
    }
}

static long imgCnt = 0;

static void PrintMaze(const char *stepName) {

    std::printf("-------------------------  %s %d ----------------------------\n", stepName, cnt);
    cnt++;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (maze[r][c].blocked) {
                std::printf("X   ");
            }
            else if (IsExitPosition(r, c)) {
                std::printf("%s   ", towerUnicodeStr);
            }
            else {
                if (maze[r][c].dirStr != nullptr) {
                    std::printf("%s   ", maze[r][c].dirStr);
                } else {
                    std::printf("    ");
                }
            }
        }
        if (r == ROWS - 1)
            std::printf("\n");
        else
            std::printf("\n\n");
    }
    std::printf("---------------------------------------------------------------\n\n\n");
    // generate an image
    MazeGenOneImage("maze", "images/HtmlMaze", imgCnt);
    imgCnt++;
}

/*
    If (r, c) is a legal position, it is not blocked and it has not been explored yet,
    then
        push its position information onto the data stack
 */
static void PushAdjacentPosition(Stack &stack, int r, int c, PositionState initState) {
    if (IsLegalPosition(r, c)) {
        if (!maze[r][c].blocked && (maze[r][c].state == NOT_VISITED)) {
            PositionInfo *pPos = &maze[r][c];
            pPos->state = initState;
            stack.Push(pPos);
        }
    }
}


/*
  State transition:

       TO_RIGHT -> TO_DOWN -> TO_LEFT -> TO_UP -> FINISHED
 */
void ExploreMaze() {
    // The stack is released automatically by its destructor (RAII)
    Stack stack;
    // Initialize the maze
    InitMaze();

    const char *stepName = "Step";
    PrintMaze(stepName);
    // Push the start position
    pStartPos->state = TO_RIGHT;
    stack.Push(pStartPos);

    while (!stack.IsEmpty()) {
        PositionInfo *pCurPos = stack.Peek();
        if (IsExitPosition(pCurPos->r, pCurPos->c)) {
            break;
        }
        switch (pCurPos->state) {
        case TO_RIGHT:
            pCurPos->dirStr = rightArrowUnicodeStr;
            pCurPos->dirStrHtml = rightArrowHtml;
            PushAdjacentPosition(stack, pCurPos->r, pCurPos->c + 1, TO_RIGHT);
            // When this position becomes the top element on the stack,
            // we need to go downward.
            pCurPos->state = TO_DOWN;
            break;
        case TO_DOWN:
            pCurPos->dirStr = downArrowUnicodeStr;
            pCurPos->dirStrHtml = downArrowHtml;
            PushAdjacentPosition(stack, pCurPos->r + 1, pCurPos->c, TO_RIGHT);
            // When this position becomes the top element on the stack,
            // we need to go leftward.
            pCurPos->state = TO_LEFT;
            break;
        case TO_LEFT:
            pCurPos->dirStr = leftArrowUnicodeStr;
            pCurPos->dirStrHtml = leftArrowHtml;
            PushAdjacentPosition(stack, pCurPos->r, pCurPos->c - 1, TO_RIGHT);
            // When this position becomes the top element on the stack,
            // we need to go upward.
            pCurPos->state = TO_UP;
            break;
        case TO_UP:
            pCurPos->dirStr = upArrowUnicodeStr;
            pCurPos->dirStrHtml = upArrowHtml;
            PushAdjacentPosition(stack, pCurPos->r - 1, pCurPos->c, TO_RIGHT);
            // When this position becomes the top element on the stack,
            // we have finished all directions.
            pCurPos->state = FINISHED;
            break;
        case FINISHED:
            pCurPos->dirStr = nullptr;
            pCurPos->dirStrHtml = nullptr;
            stack.Pop();
            break;
        default:
            break;
        }
        PrintMaze(stepName);
    }

    PrintMaze(stepName);
}

#if 0
#include <random>   // std::mt19937, std::random_device

// A random number engine, seeded with a non-deterministic random number
// (like srandom(time(NULL)) in C)
static std::mt19937 randomEngine(std::random_device{}());

/*
    This function returns the next unexplored state randomly and also updates pCurPos->state.
 */
static PositionState NextUnexploredState(PositionInfo *pCurPos) {
    long x;
    long state = static_cast<long>(pCurPos->state);
    assert(pCurPos->state != FINISHED);
    // randomly generate an integer x in {0, 1, 2, 3},
    // such that (1 << x) represents a state which has not been explored yet.
    do {
        x = static_cast<long>(randomEngine());
        x %= 4;
    } while (((1 << x) & state) != 0);

    PositionState nextState = static_cast<PositionState>(1 << x);
    pCurPos->state = static_cast<PositionState>(pCurPos->state | nextState);
    return nextState;
}


void ExploreMazeRandomly() {
    Stack stack;
    // Initialize the maze
    InitMaze();
    const char *stepName = "Random Step";
    PrintMaze(stepName);

    // pStartPos->state = NOT_VISITED;
    stack.Push(pStartPos);

    while (!stack.IsEmpty()) {
        PositionInfo *pCurPos = stack.Peek();
        if (IsExitPosition(pCurPos->r, pCurPos->c)) {
            break;
        }
        PositionState nextState;
        if (pCurPos->state != FINISHED) {
            nextState = ______Q1______;
        } else {
            nextState = FINISHED;
        }
        //
        switch (nextState) {
        case TO_RIGHT:
            pCurPos->dirStr = rightArrowUnicodeStr;
            pCurPos->dirStrHtml = rightArrowHtml;
            ______Q2______;
            break;
        case TO_DOWN:
            pCurPos->dirStr = downArrowUnicodeStr;
            pCurPos->dirStrHtml = downArrowHtml;
            ______Q3______;
            break;
        case TO_LEFT:
            pCurPos->dirStr = leftArrowUnicodeStr;
            pCurPos->dirStrHtml = leftArrowHtml;
            ______Q4______;
            break;
        case TO_UP:
            pCurPos->dirStr = upArrowUnicodeStr;
            pCurPos->dirStrHtml = upArrowHtml;
            ______Q5______;
            break;
        case FINISHED:
            pCurPos->dirStr = nullptr;
            pCurPos->dirStrHtml = nullptr;
            stack.Pop();
            break;
        default:
            break;
        }
        PrintMaze(stepName);
    }

    PrintMaze(stepName);
}
#endif



////////////////////////////// Maze2Dot (for visualizing the algorithm) ///////////////////////////////////////

static void PrintHtmlTable(FILE *dotFile) {
    std::fprintf(dotFile, "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n");
    for (int r = 0; r < ROWS; r++) {
        std::fprintf(dotFile, "<tr> \n");
        for (int c = 0; c < COLS; c++) {

            if (maze[r][c].blocked) {
                // Green block
                std::fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"green\"></td> \n");
            }
            else if (IsExitPosition(r, c)) {
                std::fprintf(dotFile, "<td width=\"30\" height=\"30\">%s</td> \n", towerHtml);
            }
            else {
                PositionInfo *pCurPos = &(maze[r][c]);
                if (pCurPos->dirStrHtml) {
                    std::fprintf(dotFile, "<td width=\"30\" height=\"30\">%s</td> \n", pCurPos->dirStrHtml);
                } else {
                    std::fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\"></td> \n");
                }
            }
        }
        std::fprintf(dotFile, "</tr> \n");
    }
    std::fprintf(dotFile, "</table> \n");
}

/*
    Dot Files
 */
static void Maze2Dot(const std::string &filePath,
                     const char *graphName,
                     [[maybe_unused]] bool displayVisited) {

    FILE *dotFile = std::fopen(filePath.c_str(), "w");

    if (dotFile) {
        std::fprintf(dotFile, "digraph %s { \n", graphName);
        std::fprintf(dotFile, "Maze [shape=none, margin=0, label=< \n");

        PrintHtmlTable(dotFile);

        std::fprintf(dotFile, "  >]; \n");
        std::fprintf(dotFile, "} \n");

        std::fclose(dotFile);
    }
}


void MazeGenOneImage(const char *graphName, const char *fileName, long seqNo) {
    char suffix[32] = {0};
    std::snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = std::string(fileName) + suffix + ".dot";
    std::string pngFileName = std::string(fileName) + suffix + ".png";

    Maze2Dot(dotFileName, graphName, true);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //std::printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    std::system(command.c_str());
}
