/*
 * EXERCISE: Mutex - Shared Counter
 *
 * Two threads increment the same global variable.
 * A mutex ensures that only one thread at a time
 * can modify the counter.
 *
 * Expected result: 200000
 */


#include <stdio.h>    
#include <pthread.h>

// shared variable: both threads access this counter
int counter = 0;

// initialize a mutex to protect the shared counter
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// function executed by both threads
void *increment(void *arg) {
    for (int i = 0; i < 100000; i++) {
        // lock: wait until the mutex is available
        pthread_mutex_lock(&mutex);

        // critical section: modify the shared variable
        counter++;

        // unlock: allow another thread to enter
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, increment, NULL);
    pthread_create(&thread2, NULL, increment, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Final counter = %d\n", counter);

    // destroy the mutex after both threads finish
    pthread_mutex_destroy(&mutex);

    return 0;
}