#include <cassert>    // assert()
#include <cstdio>     // printf() and snprintf()
#include <cstdlib>    // system(), random()
#include <string>
#include "Stack.hpp"


static constexpr int ROWS = 10;
static constexpr int COLS = 10;

// The state of a position in the maze:
//      NOT_VISITED -> TO_RIGHT -> TO_DOWN -> TO_LEFT -> TO_UP -> FINISHED
// (a plain enum rather than an enum class, because the states are also used as bit flags)
enum PositionState {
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

static int map[ROWS][COLS] = {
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

static int IsLegalPosition(int r, int c) {
    return (r >= 0) && (r < ROWS) && (c >= 0) && (c < COLS);
}

static int IsExitPosition(int r, int c) {
    if (IsLegalPosition(r, c)) {
        return (r == ROWS - 2) && (c == COLS - 1);
    } else {
        return 0;
    }    
}

static long imgCnt = 0;

static void PrintMaze(const char *stepName) {
    
    printf("-------------------------  %s %d ----------------------------\n", stepName, cnt);
    cnt++;
    
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (maze[r][c].blocked) {
                printf("X   ");
            } 
            else if (IsExitPosition(r, c)) {
                printf("%s   ", towerUnicodeStr);
            }
            else {
                if (maze[r][c].dirStr != nullptr) {
                    printf("%s   ", maze[r][c].dirStr);
                } else {
                    printf("    ");
                }
            }
        }
        if (r == ROWS - 1)
            printf("\n");
        else
            printf("\n\n");
    }
    printf("---------------------------------------------------------------\n\n\n");
    // generate an image
    MazeGenOneImage("maze", "images/HtmlMaze", imgCnt);
    imgCnt++;
}

/*
    If (r, c) is a legal position, it is not blocked and it has not been explored yet,
    then
        push its position information onto the data stack
 */
static void PushAdjacentPosition(Stack<STACK_ITEM_T> &stack, int r, int c, PositionState initState) {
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
    Stack<STACK_ITEM_T> stack;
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
        switch(pCurPos->state) {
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

    // stack is released by its destructor at the end of the function (ReleaseStack() in C)
    PrintMaze(stepName);
}

#if 0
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
        x = random();
        x %= 4;
    } while (((1 << x) & state) != 0);

    PositionState nextState = static_cast<PositionState>(1 << x);
    pCurPos->state = static_cast<PositionState>(pCurPos->state | nextState);
    return nextState;
}


void ExploreMazeRandomly() {
    Stack<STACK_ITEM_T> stack;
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
        switch(nextState) {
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

    // stack is released by its destructor at the end of the function (ReleaseStack() in C)
    PrintMaze(stepName);
}
#endif



////////////////////////////// Maze2Dot (for visualizing the algorithm) ///////////////////////////////////////

static void PrintHtmlTable(FILE *dotFile) {
    fprintf(dotFile, "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"0\"> \n");
    for (int r = 0; r < ROWS; r++) {
        fprintf(dotFile, "<tr> \n");
        for (int c = 0; c < COLS; c++) {

            if (maze[r][c].blocked) {
                // Green block
                fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"green\"></td> \n");
            }
            else if (IsExitPosition(r, c)) {
                fprintf(dotFile, "<td width=\"30\" height=\"30\">%s</td> \n", towerHtml); 
            }
            else {
                PositionInfo *pCurPos =  &(maze[r][c]);
                if (pCurPos->dirStrHtml) {
                    fprintf(dotFile, "<td width=\"30\" height=\"30\">%s</td> \n", pCurPos->dirStrHtml);
                } else {
                    fprintf(dotFile, "<td width=\"30\" height=\"30\" bgcolor=\"white\"></td> \n"); 
                }
            }
        }
        fprintf(dotFile, "</tr> \n");
    }
    fprintf(dotFile, "</table> \n");
}

/*
    Dot Files
 */
static void Maze2Dot(const std::string &filePath,
                     const std::string &graphName,
                     int displayVisited) {
    (void) displayVisited;

    FILE *dotFile = fopen(filePath.c_str(), "w");

    if (dotFile) {
        fprintf(dotFile, "digraph %s { \n", graphName.c_str());
        fprintf(dotFile, "Maze [shape=none, margin=0, label=< \n");

        PrintHtmlTable(dotFile);

        fprintf(dotFile, "  >]; \n");
        fprintf(dotFile, "} \n");

        fclose(dotFile);
    }
}


void MazeGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) {
    char suffix[32] = {0};
    snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    Maze2Dot(dotFileName, graphName, 1);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());

    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str());
}
