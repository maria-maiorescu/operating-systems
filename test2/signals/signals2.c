
#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

// Global variables
pid_t child_pid = 0;  // Stores the child's PID
int n = 0;            // Counts SIGUSR1 signals received by the child


// PARENT: Executed when Ctrl+C (SIGINT) is received
void process_a_ends(int sig) {
    int status;

    // Tell the child to terminate by sending SIGUSR2
    if (kill(child_pid, SIGUSR2) < 0) {
        printf("Error sending SIGUSR2 to child\n");
        exit(2);
    }

    // Wait for the child to finish
    wait(&status);

    // Display the child's exit code
    printf("Child ended with code %d\n", WEXITSTATUS(status));

    printf("Process a ends\n");
    exit(0);
}


// PARENT: Counts continuously and sends SIGUSR1
void process_a() {
    int i;

    // When Ctrl+C is pressed, execute process_a_ends()
    if (signal(SIGINT, process_a_ends) == SIG_ERR) {
        printf("Error setting handler for SIGINT\n");
        exit(1);
    }

    // Infinite counting loop
    for (i = 0; ; i++) {
        usleep(1000);  // Wait 1000 microseconds = 1 ms

        // Every time i is divisible by 10, notify the child
        if (i % 10 == 0)
        {
            if (kill(child_pid, SIGUSR1) < 0)
            {
                printf("Error sending SIGUSR1 to child\n");
                exit(2);
            }
        }
    }
}


// CHILD: Executed whenever SIGUSR1 is received
void process_b_writes(int sig)
{
    n++;  // Increase the number of received signals

    printf("Process b received SIGUSR1: %d\n", n);
}


// CHILD: Executed when SIGUSR2 is received
void process_b_ends(int sig)
{
    printf("Process b ends.\n");

    exit(0);  // Terminate the child successfully
}


// CHILD: Installs signal handlers and waits for signals
void process_b() {
    // Ignore Ctrl+C so the child does not terminate directly
    if (signal(SIGINT, SIG_IGN) == SIG_ERR) {
        printf("Error ignoring SIGINT in process b\n");
        exit(3);
    }

    // When SIGUSR1 arrives, execute process_b_writes()
    if (signal(SIGUSR1, process_b_writes) == SIG_ERR) {
        printf("Error setting handler for SIGUSR1\n");
        exit(4);
    }

    // When SIGUSR2 arrives, execute process_b_ends()
    if (signal(SIGUSR2, process_b_ends) == SIG_ERR) {
        printf("Error setting handler for SIGUSR2\n");
        exit(5);
    }

    // Keep the child alive to receive signals
    while (1) {
        pause();  // Wait until a signal is received
    }
}


int main() {
    // Ignore these signals before fork() to protect the child
    // until it installs its own signal handlers
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);

    // Create the child process
    child_pid = fork();

    if (child_pid < 0) {
        // fork() failed
        printf("Error creating child process\n");
        exit(1);
    }

    if (child_pid == 0) {
        // CHILD PROCESS
        process_b();
        exit(0);
    }
    else {
        // PARENT PROCESS
        process_a();
    }

    return 0;
}
