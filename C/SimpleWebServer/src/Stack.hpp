#ifndef STACK_HPP
#define STACK_HPP
#include <pthread.h>

using STACK_ITEM_T = pthread_t;

// A stack based on a linked list
class Stack {
public:
    // CreateStack()
    Stack() = default;
    // ReleaseStack()
    ~Stack();

    // The stack owns its nodes, so copying is disabled.
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    // StackPush()
    void Push(STACK_ITEM_T item);
    // StackPop()
    STACK_ITEM_T Pop();
    // StackPeek()
    STACK_ITEM_T Peek() const;
    // StackIsEmpty()
    bool IsEmpty() const;

private:
    // the definition of a node in a linked list
    struct StackNode {
        StackNode *next;
        STACK_ITEM_T item;
    };
    // the top element on stack;
    // i.e., the first element in the linked list
    StackNode *top = nullptr;
    // number of elements on stack
    long n = 0;
};

#endif
