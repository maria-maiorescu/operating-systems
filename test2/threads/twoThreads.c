/**
 * Write a C program that creates 2 threads. 
 * Each thread prints a message, then terminates. 
 * The main thread waits for both.
 */

#include <stdio.h>
#include <pthread.h>

void *myThread(void *arg) {
    // get the number of the current thread
    int id = *(int *)arg;

    printf("Hello from thread %d!\n", id);

    // terminate the current thread
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;

    // number passed to each thread 
    int id1 = 1;
    int id2 = 2;

    // create the threads
    pthread_create(&t1, NULL, myThread, &id1);
    pthread_create(&t2, NULL, myThread, &id2);

    // wait for both threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // executed after both threads to finish
    printf("Both threads finished!\n");

    return 0;
}