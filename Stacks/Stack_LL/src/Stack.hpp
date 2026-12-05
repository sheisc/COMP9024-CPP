#ifndef STACK_HPP
#define STACK_HPP

using STACK_ITEM_T = long;

// A linked-list-based stack.
// C version: struct Stack + CreateStack()/ReleaseStack()/StackPush()/StackPop()/StackPeek()/StackIsEmpty().
// In C++, the constructor/destructor (RAII) replace CreateStack()/ReleaseStack().
class Stack {
public:
    Stack();                        // CreateStack()
    ~Stack();                       // ReleaseStack()

    // A stack owns its heap-allocated nodes, so copying is disabled (avoid double delete)
    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    void Push(STACK_ITEM_T item);   // StackPush()
    STACK_ITEM_T Pop();             // StackPop()
    STACK_ITEM_T Peek() const;      // StackPeek()
    bool IsEmpty() const;           // StackIsEmpty()

private:
    // the definition of a node in a linked list
    struct StackNode {
        StackNode *next;
        STACK_ITEM_T item;
    };

    // the top element on stack; 
    // i.e., the first element in the linked list
    StackNode *top;    
    // number of elements on stack
    long n;
};

#endif
