/**
 * Write a C program that:
        1. Prints a starting message.
        2. Waits three seconds.
        3. Calls abort().
        4. Demonstrates that the instructions following abort() are never executed.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("Program started!\n");
    fflush(stdout);

    sleep(3);

    printf("Calling abort()...\n");
    fflush(stdout);

    // terminate the process abnormally
    abort();

    // this line will never execute
    printf("Program finished!\n");

    return 0;
}