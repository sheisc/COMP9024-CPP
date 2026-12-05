#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include "Stack.hpp"

// number of items, not in bytes
static constexpr long INITIAL_STACK_SIZE = 64;

// the top position when a stack is empty
static constexpr long TOP_POS_FOR_EMPTY_STACK = -1;

// Test whether the stack is full
bool Stack::IsFull() const {
    return top == size - 1;    
}

// Test whether the stack is empty
bool Stack::IsEmpty() const {
    return top == TOP_POS_FOR_EMPTY_STACK;
}

// Create a stack (the constructor plays the role of CreateStack() in C)
Stack::Stack(): size{INITIAL_STACK_SIZE}, top{TOP_POS_FOR_EMPTY_STACK}, pItems{nullptr} {
    //printf("sizeof(STACK_ITEM_T) == %ld\n", sizeof(STACK_ITEM_T));
    // new[] throws std::bad_alloc on failure (instead of returning NULL like malloc())
    pItems = new STACK_ITEM_T[INITIAL_STACK_SIZE];
}

// Release the heap space (the destructor plays the role of ReleaseStack() in C)
Stack::~Stack() {
    delete[] pItems;
}

// Push an item onto/at the top of the stack 
void Stack::Push(STACK_ITEM_T item) {
    if (IsFull()) {
        /*
            Please complete the following code in Q1-Q5.

            Q1. use new[] to allocate enough items of heap memory,
                and save the return value in a pointer variable named as newItems           
          
            Q2. call memcpy() (or std::copy()) to copy the items pointed to by pItems 
                to the heap memory pointed to by newItems

                For help, please type 'man memcpy' in the command line.

                $ man memcpy
             
            Q3. use delete[] to release the unused heap memory
            Q4. double the capacity size of the stack
            Q5. let pItems point to the heap space allocated in Q1

            You need to echo these questions in our weekly Quiz.
            Our tutors will NOT answer these questions in the tutorial.

            To test the code you have completed, you can set INITIAL_STACK_SIZE to be 2 (line 9 in Stack.cpp)
         */
    
        // Double the capacity of the stack        
        
        // Q1. ___________________
        // assert(newItems);
        // Q2. ___________________
        // Q3. ___________________
        // Q4. ___________________
        // Q5. ___________________
    }

    // Now the stack is not full. Let us do the push operation.
    top++;
    pItems[top] = item;
}

// Pop the top item from the stack
STACK_ITEM_T Stack::Pop() {
    assert(!IsEmpty());

    STACK_ITEM_T item = pItems[top];
    top--;

    return item;
}

// Peek the top item without popping
STACK_ITEM_T Stack::Peek() const {
    assert(!IsEmpty());

    STACK_ITEM_T item = pItems[top];
    return item;
}


////////////////////////////// Stack2Dot (for visualizing the algorithm) ///////////////////////////////////////

/*
    Dot Files
 */
void Stack::ToDot(const std::string &filePath,
                  const std::string &graphName,
                  int displayVisited) const {
    (void) displayVisited;

    FILE *dotFile = fopen(filePath.c_str(), "w");
    /*
        FIXME:  check sanity of the parameters.
     */
    if (dotFile) {
        fprintf(dotFile, "digraph %s {\n", graphName.c_str());
        fprintf(dotFile, "rankdir=\"LR\";\n");

        const void *pseduoStackNode = reinterpret_cast<const void *>(-8L);
        const void *pseduoTopNode = reinterpret_cast<const void *>(-16L);       

        long cur = 0; 

        if (IsEmpty()) {
            fprintf(dotFile, "\"%p\" [label=\"size=%ld, n=0\"] \n", pseduoStackNode, size);            
        } else {
            fprintf(dotFile, "\"%p\" -> \"%p\" [style=invis] \n", pseduoStackNode, static_cast<const void *>(pItems));
            fprintf(dotFile, "\"%p\" [label=\"size=%ld, n=%ld\"] \n", pseduoStackNode, size, top + 1);
        }

        while (cur <= top) {
            // test whether there is a successor
            if (cur + 1 <= top) {
                fprintf(dotFile, "\"%p\" -> \"%p\" [style=invis] \n", 
                        static_cast<const void *>(pItems + cur), static_cast<const void *>(pItems + cur + 1));
            }
            // draw the current node
            fprintf(dotFile, "\"%p\" [label=\"%ld\"] [shape=box] \n", static_cast<const void *>(pItems + cur), pItems[cur]);          
            // draw the top index
            if (cur == top) {
                fprintf(dotFile, "\"%p\" -> \"%p\" [color=orange] \n", pseduoTopNode, static_cast<const void *>(pItems + cur)); 
                fprintf(dotFile, "\"%p\" [label=\"top=%ld\"] [shape=hexagon]\n", pseduoTopNode, cur);                
            }
            cur++;
        }      
        fprintf(dotFile, "}\n");
        fclose(dotFile);
    }                
}


void Stack::GenOneImage(const std::string &graphName, const std::string &fileName, long seqNo) const {
    char suffix[32] = {0};
    snprintf(suffix, sizeof(suffix), "_%04ld", seqNo);

    std::string dotFileName = fileName + suffix + ".dot";
    std::string pngFileName = fileName + suffix + ".png";

    ToDot(dotFileName, graphName, 1);

    std::string command = "dot -T png " + dotFileName + " -o " + pngFileName;

    //printf("%s\n", command.c_str());
    
    // Execute the command in a child process (fork() + exec() on Linux)
    system(command.c_str()); 
}
