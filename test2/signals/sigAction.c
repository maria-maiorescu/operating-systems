/**
 * Write a C program that catches SIGINT using sigaction() instead of signal(). 
 * The program should continue running after Ctrl+C.
 */

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handle_signal(int sig) {
    const char message[] = "\nSIGINT received!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    struct sigaction sa;

    // set the handler
    sa.sa_handler = handle_signal;

    // start with an empty signal mask
    sigemptyset(&sa.sa_mask);

    // no special flags
    sa.sa_flags = 0;

    // register the handler for SIGINT
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    printf("Program running... Press ctrl+C!\n");
    fflush(stdout);

    while(1) {
        pause();
    }

    return 0;
}