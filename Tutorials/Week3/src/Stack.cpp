#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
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

// Create a stack
Stack::Stack()
    : size(INITIAL_STACK_SIZE),
      top(TOP_POS_FOR_EMPTY_STACK),
      pItems(new STACK_ITEM_T[INITIAL_STACK_SIZE]) {
    //std::printf("sizeof(STACK_ITEM_T) == %zu\n", sizeof(STACK_ITEM_T));
}

// Release the heap space
Stack::~Stack() {
    delete[] pItems;
}

// Push an item onto/at the top of the stack
void Stack::Push(STACK_ITEM_T item) {
    if (IsFull()) {
        /*
            Please complete the following code in Q1-Q5.

            Q1. use new[] to allocate enough heap memory (an array of STACK_ITEM_T),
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

            To test the code you have completed, you can set INITIAL_STACK_SIZE to be 2 (line 8 in Stack.cpp)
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
