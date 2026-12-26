/**
 * Write a C program that:
        1. Registers a handler for SIGALRM.
        2. Sets an alarm using alarm(5).
        3. Waits for the signal using pause().
        4. Prints a message when the alarm expires.
        5. Finishes normally.
 */

#include <stdio.h>
#include <unistd.h>
#include <signal.h>

void handle_alarm(int sig) {
    const char message[] = "Alarm received! 5 seconds passed\n";

    write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main() {
    // register the signal handler
    signal(SIGALRM, handle_alarm);

    printf("Starting a 5 second alarm...\n");
    fflush(stdout);

    // set the alarm for 5 seconds
    alarm(5);

    // wait for the signal
    pause();

    printf("Program finished\n");

    return 0;
}