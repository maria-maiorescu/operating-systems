#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Program started!\n");
    fflush(stdout);

    abort();  // Abnormally terminate the process

    printf("Program finished!\n");

    return 0;
}