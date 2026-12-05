#include <cstdio>
#include <cstdlib>
#include "Queue.hpp"

constexpr long NUM_OF_ITERATIONS = 3;

int main(void) {
    long len = 7;
    Queue queue;
    long iterationCnt = 0;
    long imgCount = 0;

    // create a sub-directory 'images' (if it is not present) in the current directory
    system("mkdir -p images");
    // remove the *.dot and *.png files in the directory 'images'
    system("rm -f images/*.dot images/*.png");

    queue.GenOneImage("CircularQueue", "images/CircularQueue", imgCount);
    imgCount++;

    while(iterationCnt < NUM_OF_ITERATIONS) {
        //len *= 2;
        printf("\n\n******************** count == %ld *********************\n\n", iterationCnt);
        for (long i = 1; i <= len; i++) { 
            QUEUE_ITEM_T item = i*10;
            printf("\nQueueEnqueue(pQueue, %ld)\n", static_cast<long>(item));       
            queue.Enqueue(item);
            queue.Print();
            queue.GenOneImage("CircularQueue", "images/CircularQueue", imgCount);
            imgCount++;
        }
        printf("\nQueuePeek(pQueue): %ld\n\n", queue.Peek());
        queue.Print();  

        while (!queue.IsEmpty()) {
            QUEUE_ITEM_T item = queue.Dequeue();
            printf("\nQueueDequeue(pQueue) returns %ld\n", item);
            queue.Print();
            queue.GenOneImage("CircularQueue", "images/CircularQueue", imgCount);
            imgCount++;            
        }        
        iterationCnt++;
    }
    // queue is released automatically by its destructor (RAII)
    return 0;
}
