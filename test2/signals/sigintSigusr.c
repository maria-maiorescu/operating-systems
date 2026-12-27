/**
 * Write a C program that:
    1. Creates a child process using fork().
    2. The child ignores SIGINT (Ctrl+C).
    3. The child waits for SIGUSR2, which tells it to terminate.
    4. The parent catches SIGINT using a handler.
    5. When Ctrl+C is pressed, the parent sends SIGUSR2 to the child.
    6. The parent waits for the child to terminate, then exits.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

// global variable that stores the child's pid
pid_t child_pid;

//child: handler for SIGUSR2
void child_ends(int sig) {
    const char message[] = " Child received SIGUSR2! Terminating...\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);

    // terminate the child
    _exit(0);
}

// parent: handler for SIGINT (ctrl+C)
void parent_ends(int sig) {
    const char message[] = "\nParent received SIGINT!\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);

    //send SIGUSR2 to the child
    kill(child_pid, SIGUSR2);
}

int main() {
    int status;

    //ignore SIGUSR2 initially
    signal(SIGUSR2, SIG_IGN);

    // create he child process
    child_pid = fork();

    if (child_pid < 0) {
        perror("fork");
        return 1;
    }

    if (child_pid == 0) {
        // ignore ctrl+C
        signal(SIGINT, SIG_IGN);

        // handle SIGUSR2
        signal(SIGUSR2,child_ends);

        //wait for signals
        while (1) {
            pause();
        }

    } else {
        // register handler for ctrl+C
        signal(SIGINT, parent_ends);

        printf("Press ctrl+C to terminate both proesses\n");
        
        fflush(stdout);

        // wait for the child proces to finish
        wait(&status);

        printf("Child ended with code %d\n", WEXITSTATUS(status));
        printf("Parent finished\n");
    }
    return 0;
}