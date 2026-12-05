#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <cassert>
#include <cstdio>

using QUEUE_ITEM_T = long;

/*
    A queue based on a singly linked list.

    The C version uses 'typedef long QUEUE_ITEM_T'; here the item type is a template parameter
    (defaulting to QUEUE_ITEM_T), and the heap space is released by the destructor (RAII).
 */
template <typename T = QUEUE_ITEM_T>
class Queue {
    // the definition of a node in a linked list
    struct QueueNode {
        QueueNode *next;
        T item;
    };

public:
    /*
        Create an empty queue (CreateQueue() in C).

                    ----------
      pQueue -----> head: NULL
                    tail: NULL
                    n   :  0
                    -----------
                   struct Queue

     */
    Queue() = default;

    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    /*
        Release the heap space occupied by the queue (ReleaseQueue() in C).

                    ----------            ----------         ----------         ----------
      pQueue -----> head         ------>     next      ------>  next      .....   next: NULL
                    tail                     item               item              item
                    n                     ----------         ----------         ----------
                    -----------
                   struct Queue           QueueNode           QueueNode           QueueNode
                                           ^                  ^
                                           ^                  ^
                                           ^                  ^
                                           cur                tmp

     */
    ~Queue() {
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

                    ----------            ----------         ----------         ----------
      pQueue -----> head         ------>     next      ------>  next      .....   next: NULL
                    tail                     item               item              item
                    n                     ----------         ----------         ----------
                    -----------
                   struct Queue           QueueNode           QueueNode           QueueNode
                                                                                  ^
                                                                                  ^
                                                                                  ^
                                                                                  pQueue->tail


                                                                    ----------
                                                    pNode ---->     next  NULL
                                                                    item
                                                                    ----------
                                                                    QueueNode

     */
    void Enqueue(const T &item) {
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

                    ----------            ----------         ----------         ----------
      pQueue -----> head         ------>     next      ------>  next      .....   next: NULL
                    tail                     item               item              item
                    n                     ----------         ----------         ----------
                    -----------
                   struct Queue           QueueNode           QueueNode           QueueNode
                                           ^                                        ^
                                           ^                                        ^
                                           ^                                        ^
                                           ^                                       pQueue->tail
                                           pNode

     */
    T Dequeue() {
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
        T item = pNode->item;
        delete pNode;
        return item;
    }

    bool IsEmpty() const {
        return n == 0;
    }

    T Peek() const {
        assert(!IsEmpty());
        return head->item;
    }

    // for debugging
    void PrintQueue() const {
        QueueNode *cur = head;
        std::printf("Queue: ");
        while (cur != nullptr) {
            std::printf("%ld", static_cast<long>(cur->item));
            cur = cur->next;
            if (cur) {
                std::printf(" --> ");
            }
        }
        std::printf("\n");
    }

private:
    // (1) point to the first node in the queue (2) nullptr when the queue is empty
    QueueNode *head = nullptr;
    // (1) point to the last node in the queue  (2) nullptr when the queue is empty
    QueueNode *tail = nullptr;
    // number of elements in the queue
    long n = 0;
};

#endif
