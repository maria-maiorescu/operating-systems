/**
 * Child calculates the sum of 5 numbers
 * and sends it to the parent.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int pfd[2];
    pid_t pid;
    int sum = 0;

    if (pipe(pfd) < 0) {
        printf("Error creating the pipe\n");
        exit(1);
    }

    if ((pid = fork()) < 0) {
        printf("Error while forking\n");
        exit(1);
    }

    if (pid == 0) {
        // close the reading end
        close(pfd[0]);

        int numbers[5] = {10, 20, 30, 40, 50};

        for (int i = 0; i < 5; i++) {
            sum += numbers[i];
        }

        // send the sum to the parent
        write(pfd[1], &sum, sizeof(sum));

        // close the writing end
        close(pfd[1]);
        exit(0);
    }

    else {
        //close the writing end
        close(pfd[1]);

        // read the sum sent 
        read(pfd[0], &sum, sizeof(sum));

        printf("Parent received the sum: %d\n", sum);

        //close the reading end
        close(pfd[0]);
        
        wait(NULL);
        exit(0);
    }

    return 0;
}