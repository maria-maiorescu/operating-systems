/**
 * 6 threads total: 1 main thread + 5 producer threads.
   Shared array: char array[5] = {'#', '#', '#', '#', '#'};
   Each producer writes its assigned character (A–E) at a random array position.
   Producer A performs 100,000 writes, B performs 200,000, ..., E performs 500,000.
   The main thread continuously displays the array while producers are running.
   At the end, the main thread uses pthread_join() to collect their results.
 */


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdatomic.h>

char letters[] = "ABCDE";       // chars assigned to the 5 producer threads
atomic_char a[5];                // shared array where producers write characters

// each element indicates whether a producer has finished
// 0 = still running; 1 = finished
atomic_int done[5]; 

void *producer(void * arg) {
    int id = *(int *)arg;       // get the id passed when the thread was created

    for (int i = 0; i < (id + 1) * 1000; i++) {
        // choose a random pos between 0-4
        int pos = rand() % 5;   

        // write the character assigned to its thread
        a[pos] = letters[id];
    }

    // mark this producer as finished
    done[id] = 1;

    // terminate the thread
    return NULL;
}

int main() {
    // store the identifiers of the 5 producer threads
    pthread_t t[5];

    // give each producer a different id
    int id[5] = {0, 1, 2, 3, 4};

    // initialize the shared array with '#'
    // initially, no producer has finished
    for (int i = 0; i < 5; i++) {
        a[i] = '#';
        done[i] = 0;
    }


    // create the 5 producer threads
    for(int i = 0; i < 5; i++) {
        pthread_create(&t, NULL, producer, &id[i]);
    }

    // Count how many producers have finished
    int finished = 0;

    // Main thread continuously displays the array
    // Stop only when all 5 producers have finished
    while (finished < 5) {
        // Reset the counter for each check
        finished = 0;

        for (int i = 0; i < 5; i++) {
            // Display the character at position i
            printf("%c", a[i]);

            // Add 1 if producer i has finished
            finished += done[i];
        }

        // Move to the next line after displaying 5 characters
        printf("\n");
    }

    // Wait for all producers and release their resources
    for (int i = 0; i < 5; i++) {
        // NULL = we don't need the thread's return value
        pthread_join(t[i], NULL);
    }

    
    return 0;
}