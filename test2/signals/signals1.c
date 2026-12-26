#include <stdio.h>
#include <signal.h>
#include <unistd.h>

// Function executed when SIGINT is received
void handler(int signum) {
    const char message[] = "SIGINT received!\n";

    // write() is safe to use inside a signal handler
    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    // STEP 1: Install the handler for SIGINT (Ctrl+C)
    if (signal(SIGINT, handler) == SIG_ERR) {
        perror("Error installing signal handler");
        return 1;
    }

    // STEP 2: Keep the program running
    while (1) {
        pause();  // Wait until a signal is caught
    }

    return 0;
}