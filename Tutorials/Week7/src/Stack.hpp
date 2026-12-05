#ifndef STACK_HPP
#define STACK_HPP

// Used to save the node id of a graph in Week7
using STACK_ITEM_T = long;

// The type definition of our Stack (based on a linked list)
class Stack {
public:
    // Create a stack
    Stack() = default;
    // Release the heap space (the destructor is called automatically, RAII)
    ~Stack();

    // A stack owns its nodes, so copying is disabled
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void Push(STACK_ITEM_T item);

    STACK_ITEM_T Pop();

    STACK_ITEM_T Peek() const;

    bool IsEmpty() const;

    // For debugging
    void PrintStack() const;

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
