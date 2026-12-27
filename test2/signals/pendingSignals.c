/**
 * Write a C program that blocks SIGINT for five seconds. 
 * During that time, press Ctrl+C. 
 * After five seconds, the program checks 
 *  whether SIGINT is pending, then unblocks it.
 */


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handle_signal(int sig) {
    const char message[] = "SIGINT received!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    sigset_t mask;
    sigset_t pending;

    // register the handler
    signal(SIGINT, handle_signal);

    // create a mask containing SIGINT
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);

    // block SIGINT
    sigprocmask(SIG_BLOCK, &mask, NULL);

    printf("SIGINT is blocked for 5 seconds!\n");
    printf("Press NOW ctrl+C!\n");
    fflush(stdout);

    sleep(5);

    // get the pending signals
    sigpending(&pending);

    // check whether SIGINT is pending 
    if (sigismember(&pending, SIGINT)) {
        printf("\nSIGINT is pending!\n");

    } else {
        printf("\nSIGINT is NOT pending!\n");
    }

    fflush(stdout);

    printf("Unblocking SIGINT...\n");
    fflush(stdout);

    // unblock SIGINT
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    printf("Program finished!\n");

    return 0;
}

