#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <cassert>
#include <cstdio>

/*
    A generic queue based on a singly linked list.

    In C, the item type was fixed via "typedef ... QUEUE_ITEM_T;".
    In C++, we use a class template instead: Queue<T>.
 */
template <typename T>
class Queue {
public:
    using QUEUE_ITEM_T = T;

    // Create an empty queue.
    Queue() = default;
    // Release the heap space occupied by the queue (RAII).
    ~Queue();
    // Copying a queue is not needed in our projects
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    void Enqueue(QUEUE_ITEM_T item);
    QUEUE_ITEM_T Dequeue();
    bool IsEmpty() const { return n == 0; }
    QUEUE_ITEM_T Peek() const;
    // for debugging
    void Print() const;

private:
    // the definition of a node in a linked list
    struct QueueNode {
        QueueNode *next;
        QUEUE_ITEM_T item;
    };
    // (1) point to the first node in the queue (2) nullptr when the queue is empty
    QueueNode *head = nullptr;
    // (1) point to the last node in the queue  (2) nullptr when the queue is empty
    QueueNode *tail = nullptr;
    // number of elements in the queue
    long n = 0;
};

template <typename T>
void Queue<T>::Print() const {
    QueueNode *cur = head;
    printf("Queue: ");
    while (cur != nullptr) {
        printf("%p", static_cast<const void *>(cur->item));
        cur = cur->next;
        if (cur) {
            printf(" --> ");
        }
    }
    printf("\n");
}

/*
    Release the heap space occupied by the queue.

                ----------            ----------         ----------         ----------
  this  ----->  head         ------>     next      ------>  next      .....   next: nullptr
                tail                     item               item              item
                n                     ----------         ----------         ----------
                -----------
               Queue                  QueueNode           QueueNode           QueueNode
                                       ^                  ^
                                       cur                tmp
 */
template <typename T>
Queue<T>::~Queue() {
    QueueNode *cur = head;
    // free the heap space of all nodes in the queue
    while (cur != nullptr) {
        QueueNode *tmp = cur->next;
        delete cur;
        cur = tmp;
    }
}

/*
    Add one node at the tail of the queue.
 */
template <typename T>
void Queue<T>::Enqueue(QUEUE_ITEM_T item) {
    // The node pointed to by pNode is inserted as the last node in the queue
    QueueNode *pNode = new QueueNode{nullptr, item};
    // Test whether the queue is empty
    if (IsEmpty()) {
        head = pNode;
        tail = pNode;
    } else {
        tail->next = pNode;
        tail = pNode;
    }
    // increase the number of nodes by 1
    n++;
}

/*
    Remove the first node from the queue.
 */
template <typename T>
typename Queue<T>::QUEUE_ITEM_T Queue<T>::Dequeue() {
    assert(!IsEmpty());
    // let pNode point to the first node
    QueueNode *pNode = head;
    // remove the first node from the queue
    head = pNode->next;
    // If the queue becomes empty after Dequeue(),
    // we also need to set tail to be nullptr
    if (head == nullptr) {
        tail = nullptr;
    }
    // decrease the number of nodes by 1
    n--;
    // save the data in a local variable on call stack before deleting pNode
    QUEUE_ITEM_T item = pNode->item;
    delete pNode;
    return item;
}

template <typename T>
typename Queue<T>::QUEUE_ITEM_T Queue<T>::Peek() const {
    assert(!IsEmpty());
    return head->item;
}

#endif
