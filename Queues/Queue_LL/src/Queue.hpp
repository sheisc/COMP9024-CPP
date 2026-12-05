#ifndef QUEUE_HPP
#define QUEUE_HPP

using QUEUE_ITEM_T = long;

// The type definition of Queue (based on a linked list)
class Queue {
public:
    // Create an empty queue (CreateQueue() in C)
    Queue() = default;
    // Release the heap space occupied by the queue (ReleaseQueue() in C)
    ~Queue();
    // The queue owns its nodes, so copying is not allowed.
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

#endif
