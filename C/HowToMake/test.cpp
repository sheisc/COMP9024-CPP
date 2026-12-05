int lineNumber;
const char *fileName;
#define THIS_YEAR 2024
int main() {
    long year = THIS_YEAR;
    lineNumber = __LINE__;
    fileName = __FILE__;
    return 0;
}
