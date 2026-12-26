/**
 * Write a C program that:
        1. Defines a handler for SIGUSR1.
        2. Displays "Program started.".
        3. Sends SIGUSR1 to itself using raise().
        4. When the signal is received, displays "SIGUSR1 received!".
        5. Continues execution and displays "Program finished.".
 */


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// Function executed when SIGUSR1 is received
void handle_signal(int sig) {
    const char message[] = "SIGUSR1 received!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    // Associate SIGUSR1 with our handler
    signal(SIGUSR1, handle_signal);

    printf("Program started...\n");
    fflush(stdout);

    // Send SIGUSR1 to the current process
    raise(SIGUSR1);

    // Execution continues after the handler finishes
    printf("Program finished\n");

    return 0;
}