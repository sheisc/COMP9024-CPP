#ifndef STACK_HPP
#define STACK_HPP

#include <cassert>
#include <cstdio>

using STACK_ITEM_T = long;

/*
    A stack based on a singly linked list.

    The C version uses 'typedef long STACK_ITEM_T'; here the item type is a template parameter
    (defaulting to STACK_ITEM_T), and the heap space is released by the destructor (RAII).
 */
template <typename T = STACK_ITEM_T>
class Stack {
    // the definition of a node in a linked list
    struct StackNode {
        StackNode *next;
        T item;
    };

public:
    /***********************  Iterator interface for a stack ******************/
    class StackIterator {
    public:
        explicit StackIterator(const StackNode *pStackElement) : pStackElement(pStackElement) {}

        bool HasNext() const {
            return pStackElement != nullptr;
        }

        T NextItem() {
            assert(pStackElement != nullptr);
            T item = pStackElement->item;
            pStackElement = pStackElement->next;
            return item;
        }

    private:
        const StackNode *pStackElement;
    };

    // Create a stack (CreateStack() in C)
    Stack() = default;

    Stack(const Stack &) = delete;
    Stack &operator=(const Stack &) = delete;

    /*
        Release the heap space (ReleaseStack() in C)

                    ----------            ----------         ----------         ----------
      pStack -----> top         ------>     next      ------>  next      .....   next: NULL
                    n                       item               item              item
                    ----------            ----------         ----------         ----------
                   struct Stack           StackNode          StackNode           StackNode
                                            ^                 ^
                                            ^                 ^
                                            ^                 ^
                                            cur               tmp
     */
    ~Stack() {
        StackNode *cur = top;
        while (cur != nullptr) {
            StackNode *tmp = cur->next;
            delete cur;
            cur = tmp;
        }
    }

    // Test whether the stack is empty
    bool IsEmpty() const {
        return n == 0;
    }

    /*
        Push an item onto/at the top of the stack.

                    ----------            ----------         ----------         ----------
      pStack -----> top         ------>     next      ------>  next      .....   next: NULL
                    n                       item               item              item
                    ----------            ----------         ----------         ----------
                   struct Stack           StackNode          StackNode           StackNode


                             ----------
              pNode ---->     next
                              item
                             ----------
                            StackNode

     */
    void Push(const T &item) {
        // save the item in the StackNode and
        // let the node pointed to by pNode be the first node in the linked list
        StackNode *pNode = new StackNode{top, item};
        top = pNode;
        // increase the number of elements by 1
        n++;
    }

    /*
       Pop the top item from the stack.

       (1)  Before popping
                    ----------            ----------         ----------         ----------
      pStack -----> top         ------>     next      ------>  next      .....   next: NULL
                    n                       item               item              item
                    ----------            ----------         ----------         ----------
                   struct Stack           StackNode          StackNode           StackNode
                                           ^
                                           ^
                                           ^
                                    StackNode *top

       (2)  After popping
                    ----------                               ----------          ----------
      pStack ----->   top        ----------------------->     next        .....   next: NULL
                       n                                      item                item
                    ----------                               ----------          ----------
                   struct Stack                              StackNode            StackNode
                                        ----------
                                         next
                                         item
                                        ----------
                                        StackNode
                                           ^
                                           ^
                                           ^
                                    StackNode *top
     */
    T Pop() {
        assert(!IsEmpty());
        // let 'pTop' point to the first node in the linked list
        StackNode *pTop = top;
        // remove the first node from the linked list
        top = pTop->next;
        // decrease the number of elements by 1
        n--;
        // save the data in a local variable on call stack before deleting the node
        T item = pTop->item;
        // free the heap space
        delete pTop;
        return item;
    }

    // Peek the top item without popping
    T Peek() const {
        assert(!IsEmpty());
        return top->item;
    }

    // For debugging
    void PrintStack() const {
        StackNode *cur = top;
        std::printf("Stack: ");
        while (cur != nullptr) {
            std::printf("%ld", static_cast<long>(cur->item));
            cur = cur->next;
            if (cur) {
                std::printf(" ");
            }
        }
        std::printf("\n");
    }

    StackIterator GetIterator() const {
        return StackIterator(top);
    }

private:
    // the top element on stack;
    // i.e., the first element in the linked list
    StackNode *top = nullptr;
    // number of elements on stack
    long n = 0;
};

void TestIterator();

#endif
