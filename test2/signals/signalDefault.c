/**
 * Write a C program that:
        1. Ignores SIGINT for five seconds.
        2. Restores the default behavior.
        3. Waits for Ctrl+C to terminate the program.
 */


#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main() {
    //ignore SIGINT
    signal(SIGINT, SIG_IGN);

    printf("SIGINT is ignored for 5 seconds!\n");
    printf("Try pressing ctrl+C now!\n");
    fflush(stdout);

    sleep(5);

    // restore default SIGINT behavior
    signal(SIGINT, SIG_DFL);

    printf("SIGINT is back to normal\n");
    printf("Pres ctrl+C to terminate the program\n");
    fflush(stdout);

    while(1) {
        pause();
    }

    return 0;
}