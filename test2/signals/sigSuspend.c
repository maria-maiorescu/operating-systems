/**
 * Write a C program that:
        1. Blocks SIGINT.
        2. Waits three seconds.
        3. Uses sigsuspend() to temporarily unblock SIGINT and wait for it.
        4. Handles Ctrl+C.
        5. Restores the original signal mask and finishes.
 */


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// Handler for SIGINT
void handle_sigint(int sig) {
    const char message[] = "SIGINT received!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    sigset_t mask;
    sigset_t oldmask;

    // Register the handler
    signal(SIGINT, handle_sigint);

    // Create a mask containing SIGINT
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);

    // Block SIGINT and save the old mask
    sigprocmask(SIG_BLOCK, &mask, &oldmask);

    printf("SIGINT is blocked for 3 seconds.\n");
    printf("Press Ctrl+C now or while waiting.\n");
    fflush(stdout);

    sleep(3);

    printf("Waiting for SIGINT...\n");
    fflush(stdout);

    // Temporarily use the original mask while waiting
    sigsuspend(&oldmask);

    printf("SIGINT handler finished.\n");

    // Restore the original mask
    sigprocmask(SIG_SETMASK, &oldmask, NULL);

    printf("Program finished.\n");

    return 0;
}
