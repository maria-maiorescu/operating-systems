/**
 * Write a C program that:
        1. Registers a handler for SIGINT.
        2. Creates a signal mask containing SIGINT.
        3. Blocks SIGINT for five seconds.
        4. Unblocks SIGINT.
        5. Demonstrates that a Ctrl+C pressed during 
            the blocked period is handled only after unblocking.
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// handle for SIGINT
void handle_sigint(int sig) {
    const char message[] = "SIGINT received!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    sigset_t mask;

    //regiter the handler
    signal(SIGINT, handle_sigint);

    // create an empty signal set
    sigemptyset(&mask);

    // add SIGINT to the set
    sigaddset(&mask, SIGINT);

    // block SIGINT
    sigprocmask(SIG_BLOCK, &mask, NULL);

    printf("SIGINT is blocked for 5 seconds\n");
    printf("Press ctr+C now!\n");
    fflush(stdout);

    sleep(5);

    printf("Unblocking SIGINT...\n");
    fflush(stdout);

    // unblocking SIGINT
    sigprocmask(SIG_UNBLOCK, &mask, NULL);

    printf("Program finished!\n");

    return 0;
}