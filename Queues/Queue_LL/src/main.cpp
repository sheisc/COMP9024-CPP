#include <cstdio>
#include <vector>
#include "Queue.hpp"

int main(void) {
    std::vector<long> arr = {30, 20, 50, 60, 70};
    Queue queue;

    for (long x: arr) { 
        printf("\nQueueEnqueue(pQueue, %ld)\n", x);       
        queue.Enqueue(x);
        queue.Print();
    }
    printf("\nQueuePeek(pQueue): %ld\n\n", queue.Peek());
    queue.Print();

    while (!queue.IsEmpty()) {
        QUEUE_ITEM_T item = queue.Dequeue();
        printf("\nQueueDequeue(pQueue) returns %ld\n", item);
        queue.Print();
    }
    // queue is released automatically by its destructor (RAII)
    return 0;
}
