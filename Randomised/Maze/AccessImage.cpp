#include <cstdio>
#include <chrono>

static constexpr int ROWS = 1024;
static constexpr int COLS = 2048;

/*
    img[0][0], img[0][1], ..., img[0][2047],
    img[1][0], img[1][1], ..., img[1][2047],

    ...

    img[1023][0], ....         img[1023][2047]
 */

int img[ROWS][COLS];

/**********************************************************
    Time complexity:

        O(ROWS * COLS)
  
    Access the image column by column.  (Much slower)

       TimeNeeded in F() = 12455973 us

       img[0][0], img[1][0], img[2][0], ...
 **********************************************************/
void F(){
    for(int col = 0; col < COLS; col++){
        for(int row = 0; row < ROWS; row++){
            img[row][col] = 0;
        }
    }
}
/************************************************************
    Time complexity:

        O(ROWS * COLS)

    Access the image row by row.   (Much faster)
  
        TimeNeeded in G() = 1135229 us

        img[0][0], img[0][1], img[0][2],  ...
 ************************************************************/
void G(){
    for(int row = 0; row < ROWS; row++){
        for(int col = 0; col < COLS; col++){
            img[row][col] = 0;
        }
    }
}

// C version: gettimeofday(); C++: std::chrono
unsigned long get_time_in_us(){
    using namespace std::chrono;
    return duration_cast<microseconds>(system_clock::now().time_since_epoch()).count();
}

void Test(void (* func)(), const char *funcName){
    unsigned long from, to;
    from = get_time_in_us();
    for(int i = 0; i < 1000; i++){
        func();
    }
    to = get_time_in_us();
    printf("TimeNeeded in %s = %ld us\n", funcName, to - from);
}

/**************************************************

$ g++ -std=c++17 AccessImage.cpp -o AccessImage
$ ./AccessImage

TimeNeeded in F() = 12455973 us
TimeNeeded in G() = 1135229 us
 **************************************************/
int main(){
    Test(F, "F()");
    Test(G, "G()");
}
