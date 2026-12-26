/**
 * Write a C program that:
        1. Creates a child process using fork().
        2. The child installs a handler for SIGUSR1.
        3. The parent sends SIGUSR1 to the child using kill().
        4. The child displays "Child received SIGUSR1!".
        5. Both processes terminate normally.
 */


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

// Function executed by the child when SIGUSR1 arrives
void handle_signal(int sig) {
    const char message[] = "Child received SIGUSR1!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    pid_t pid;

    // Create a child process
    pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    // CHILD PROCESS
    if (pid == 0) {
        // Register the SIGUSR1 handler
        signal(SIGUSR1, handle_signal);

        // Wait until SIGUSR1 arrives
        pause();

        printf("Child finished\n");
        exit(0);

    } else {        // PARENT PROCESS

        // Give the child time to install its handler
        sleep(1);

        // Send SIGUSR1 to the child
        kill(pid, SIGUSR1);

        // Wait for the child to terminate
        wait(NULL);

        printf("Parent finished.\n");
    }

    return 0;
}
