/**
 * Write a C program that:
        1. Defines a function called handle_signal(int sig).
        2. Uses signal() to associate SIGINT with that function.
        3. Displays "Program running...".
        4. Waits for signals.
        5. Whenever the user presses Ctrl+C, displays "SIGINT received!" without terminating the program.
 */


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// STEP 1: Create the signal handler
void handle_signal(int sig) {
    const char message[] = "SIGINT received!\n";

    // display the message
    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

// when pressing ctrl+C -> the program does not terminate, but
// it prints the message: SIGINT received!

int main() {
    // STEP 2: Associate SIGINT with handle_signal()
    signal(SIGINT, handle_signal);

    printf("Program running...\n");

    fflush(stdout);

    // STEP 3: Keep waiting for signals
    while (1) {
        pause();
    }

    return 0;
}
