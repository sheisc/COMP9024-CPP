#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <memory>

using QUEUE_ITEM_T = long;

/*
    C -> C++ mapping:
        CreateQueue()   ->  Queue::Queue() (constructor)
        ReleaseQueue()  ->  Queue::~Queue() (destructor)
        QueueEnqueue()  ->  Queue::Enqueue()
        QueueDequeue()  ->  Queue::Dequeue()
        QueueIsEmpty()  ->  Queue::IsEmpty()
        QueuePeek()     ->  Queue::Peek()
        PrintQueue()    ->  Queue::Print()
 */
class Queue {
public:
    Queue() = default;
    ~Queue();

    // A queue owns its nodes; copying is disabled
    Queue(const Queue &) = delete;
    Queue &operator=(const Queue &) = delete;

    void Enqueue(QUEUE_ITEM_T item);

    QUEUE_ITEM_T Dequeue();

    bool IsEmpty() const;

    QUEUE_ITEM_T Peek() const;

    // for debugging
    void Print() const;

private:
    // the definition of a node in a linked list
    struct QueueNode {
        // each node owns the next node
        std::unique_ptr<QueueNode> next;
        QUEUE_ITEM_T item;
    };

    // (1) point to (and own) the first node in the queue (2) nullptr when the queue is empty
    std::unique_ptr<QueueNode> head;
    // (1) point to the last node in the queue  (2) nullptr when the queue is empty
    QueueNode *tail = nullptr;
    // number of elements in the queue
    long n = 0;
};

#endif
