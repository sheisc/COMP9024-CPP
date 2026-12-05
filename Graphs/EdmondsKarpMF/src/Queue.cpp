#include <cassert>
#include <iostream>
#include "Queue.hpp"


void Queue::Print() const {
    const QueueNode *cur = head.get();
    std::cout << "Queue: ";
    while (cur != nullptr) {
        std::cout << cur->item;
        cur = cur->next.get();
        if (cur) {
            std::cout << " --> ";
        }
    }
    std::cout << "\n";
}

/*
    Release the heap space occupied by the queue.

                ----------            ----------         ----------         ----------
       this --> head         ------>     next      ------>  next      .....   next: nullptr
                tail                     item               item              item
                n                     ----------         ----------         ----------
                -----------
                Queue                 QueueNode           QueueNode           QueueNode

    The nodes are released one by one in a loop (rather than by the recursive
    destructors of std::unique_ptr), so that a very long queue cannot overflow the call stack.
 */
Queue::~Queue() {
    std::unique_ptr<QueueNode> cur = std::move(head);
    while (cur) {
        cur = std::move(cur->next);
    }
}

/*
    Add one node at the tail of the queue.

                ----------            ----------         ----------         ----------
       this --> head         ------>     next      ------>  next      .....   next: nullptr
                tail                     item               item              item
                n                     ----------         ----------         ----------
                -----------
                Queue                 QueueNode           QueueNode           QueueNode
                                                                              ^
                                                                              ^
                                                                              ^
                                                                              tail


                                                                ----------
                                                pNode ---->     next  nullptr
                                                                item
                                                                ----------
                                                                QueueNode

 */
void Queue::Enqueue(QUEUE_ITEM_T item) {
    auto pNode = std::make_unique<QueueNode>();
    // The node pointed to by pNode is inserted as the last node in the queue
    pNode->item = item;
    QueueNode *raw = pNode.get();
    // Test whether the queue is empty
    if (IsEmpty()) {
        head = std::move(pNode);
    } else {
        tail->next = std::move(pNode);
    }
    tail = raw;
    // increase the number of nodes by 1
    n++;
}

/*
    Remove the first node from the queue.

                ----------            ----------         ----------         ----------
       this --> head         ------>     next      ------>  next      .....   next: nullptr
                tail                     item               item              item
                n                     ----------         ----------         ----------
                -----------
                Queue                 QueueNode           QueueNode           QueueNode
                                       ^                                        ^
                                       ^                                        ^
                                       ^                                       tail
                                       pNode

 */
QUEUE_ITEM_T Queue::Dequeue() {
    assert(!IsEmpty());
    // let pNode take ownership of the first node
    std::unique_ptr<QueueNode> pNode = std::move(head);
    // remove the first node from the queue
    head = std::move(pNode->next);
    // If the queue becomes empty after Dequeue(),
    // we also need to set tail to be nullptr
    if (head == nullptr) {
        tail = nullptr;
    }
    // decrease the number of nodes by 1
    n--;
    // the node is freed automatically when pNode goes out of scope
    return pNode->item;
}

bool Queue::IsEmpty() const {
    return n == 0;
}

QUEUE_ITEM_T Queue::Peek() const {
    assert(!IsEmpty());
    return head->item;
}
