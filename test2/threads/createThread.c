#include <stdio.h>
#include <pthread.h>

void *myThread(void *arg) {
    printf("Hello from thread!\n");

    // exits the thread function
    return NULL;
}

int main() {
    pthread_t t;    //declares a thread identifier 

    // creates the thread and starts mtThread
    pthread_create(&t, NULL, myThread, NULL);  

    // makes the main thread wait for t to finish
    pthread_join(t, NULL);                      

    return 0;
}

