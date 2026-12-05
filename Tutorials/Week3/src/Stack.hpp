#ifndef STACK_HPP
#define STACK_HPP

using STACK_ITEM_T = long;

// The type definition of our Stack
class Stack {
public:
    // Create a stack (the constructor allocates the heap space)
    Stack();
    // Release the heap space (the destructor is called automatically, RAII)
    ~Stack();

    // A stack owns its heap memory, so copying is disabled
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    // Push an item onto/at the top of the stack
    void Push(STACK_ITEM_T item);
    // Pop the top item from the stack
    STACK_ITEM_T Pop();
    // Peek the top item without popping
    STACK_ITEM_T Peek() const;
    // Test whether the stack is empty
    bool IsEmpty() const;

private:
    // Test whether the stack is full
    bool IsFull() const;

    // the current capacity size of a stack, in the number of items, not in bytes
    long size;
    // the stack top position
    long top;
    // pItems points to an array dynamically allocated in heap
    STACK_ITEM_T *pItems;
};

#endif
