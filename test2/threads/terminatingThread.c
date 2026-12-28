#include <stdio.h>
#include <pthread.h>

void *myThread(void *arg) {
    printf("Thread running...\n");

    // terminates the calling thread
    pthread_exit(NULL);
}

int main() {
    pthread_t t;

    pthread_create(&t, NULL, myThread, NULL);

    // waits for a joinable thread
    // and optionally retrieves its result
    pthread_join(t, NULL);

    printf("Thread finished!\n");

    return 0;
}