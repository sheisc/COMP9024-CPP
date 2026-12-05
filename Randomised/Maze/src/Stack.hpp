#ifndef STACK_HPP
#define STACK_HPP
#include "Maze.hpp"

// A linked-list-based stack.
//
// In C, the item type is fixed by "typedef struct PositionInfo *STACK_ITEM_T;" in Stack.h.
// In C++, Stack is a class template; the member functions are defined in Stack.cpp,
// which explicitly instantiates Stack<STACK_ITEM_T> (i.e., Stack<PositionInfo *>).
//
// C version: struct Stack + CreateStack()/ReleaseStack()/StackPush()/StackPop()/StackPeek()/StackIsEmpty().
// In C++, the constructor/destructor (RAII) replace CreateStack()/ReleaseStack().
template <typename T>
class Stack {
public:
    Stack();                    // CreateStack()
    ~Stack();                   // ReleaseStack()

    // A stack owns its heap-allocated nodes, so copying is disabled (avoid double delete)
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void Push(T item);          // StackPush()
    T Pop();                    // StackPop()
    T Peek() const;             // StackPeek()
    bool IsEmpty() const;       // StackIsEmpty()

private:
    // the definition of a node in a linked list
    struct StackNode {
        StackNode *next;
        T item;
    };

    // the top element on stack; 
    // i.e., the first element in the linked list
    StackNode *top;    
    // number of elements on stack
    long n;
};

using STACK_ITEM_T = PositionInfo *;

#endif
