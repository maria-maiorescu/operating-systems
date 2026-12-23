/**
 * The child sends the number 25 through a pipe, 
 * and the parent receives and displays it.
*/


#include <stdio.h>      // printf(), perror()
#include <stdlib.h>     // exit()
#include <unistd.h>     // pipe(), fork(), read(), write(), close()
#include <string.h>     // strlen()
#include <sys/wait.h>   // wait()
#include <sys/types.h>

int main() {
    int pfd[2]; // pfd[0] = read; pfd[1] = write
    pid_t pid;
    int number;

    if (pipe(pfd) < 0) {
        printf("Error creating the pipe\n");
        exit(1);
    }

    if ((pid = fork()) < 0) {
        printf("Error while forking\n");
        exit(1);
    }

    // child process
    if (pid == 0) {
        // close the reading end
        // the child only writes 
        close(pfd[0]);

        number = 25;    // set the number that needs to be sent

        // send the number to the parent
        write(pfd[1], &number, sizeof(number));

        // close the writing end
        close(pfd[1]);

        exit(0);
    } 
    
    // parent process
    else {
        // close the writing end
        // the parent only reads
        close(pfd[1]);

        // recieve the number that was sent
        read(pfd[0], &number, sizeof(number));

        printf("Parent received: %d\n", number);

        //close the reading end
        close(pfd[0]);

        // wait for the child to finish
        wait(NULL);

        exit(0);
    }

    return 0;
}