/********************************************************************************
            How to Use

    (C++ port: std::thread and std::mutex replace pthread_create()/pthread_join()
     and pthread_mutex_lock()/pthread_mutex_unlock().)

                                                            COMP9024

 ***********************************************************************************/

#include <cstdio>
#include <cstdlib>
#include <thread>
#include <mutex>
#include <vector>
#include <system_error>


static constexpr long N_LOOPS = 1000 * 1000;

static constexpr long N_THREADS = 8;

// mutually exclusive
std::mutex mtx;
// ticket counter
long counter = 0;

//#define USE_OUR_MUTEX_LOCK

/*
    Increase the counter.
 */
static void run(long arg) {  
    (void) arg;
    for (long i = 0; i < N_LOOPS; i++) {
#ifdef USE_OUR_MUTEX_LOCK          
        mtx.lock();
        counter = counter + 1;
        mtx.unlock();
        // In idiomatic C++, we would rather write:
        //     std::lock_guard<std::mutex> guard(mtx);   // unlocked automatically at the end of the scope (RAII)
        //     counter = counter + 1;
#else
        // A data race: several threads read and write 'counter' at the same time without a lock
        counter = counter + 1;
#endif
    }
}


int main() {
    std::vector<std::thread> workers;

    for (long k = 0; k < N_THREADS; k++) {
        /*
            std::thread(function, args...) creates and starts a new thread running function(args...).

            On failure, the constructor throws std::system_error.
         */   
        try {
            workers.emplace_back(run, k);
        } catch (const std::system_error &) {
            exit(-1);
        }
    }
    // The main thread waits until all sub-threads have finished.
    for (std::thread &t: workers) {
        t.join();
    }
    //
    printf("counter == %ld\n", counter);
    return 0;
}
