/**
 * Write a C program that:
    1. Creates a child process using fork().
    2. The child installs two signal handlers.
    3. The parent sends SIGUSR1, and the child displays "Child received SIGUSR1!".
    4. The parent sends SIGUSR2, and the child displays "Child received SIGUSR2! Terminating...".
    5. The child terminates, and the parent waits for it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

void handle_usr1(int sig) {
    const char message[] = "Child received SIGUSR1!\n";
    
    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

void handle_usr2(int sig) {
    const char message[] = "Child received SIGUSR2! Terminating...\n";

    write (STDOUT_FILENO, message, sizeof(message) - 1);   
    
    _exit(0);
}

int main() {
    pid_t pid;

    // install the handlers before fork(), so the child inherits them
    signal(SIGUSR1, handle_usr1);
    signal(SIGUSR2, handle_usr2);


    pid = fork();

    if (pid < 0) {
        perror("Fork");
        return 1;
    }

    if (pid == 0) {
        // wait for the signals until SIGUSR2 is received
        while (1) {
            pause();
        }

    } else {
        sleep(1);

        // the first notification
        kill(pid, SIGUSR1);

        sleep(1);

        // the second notification: request termintion
        kill(pid, SIGUSR2);

        // wait the child to terminate
        wait(NULL);

        printf("Parent finished\n");
    }
    return 0;
}