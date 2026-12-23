#include <stdio.h>       // printf(), perror()
#include <stdlib.h>      // exit()
#include <unistd.h>      // pipe(), fork(), dup2(), read(), close()
#include <sys/types.h>   // pid_t
#include <sys/wait.h>    // wait()

int main() {
    int pfd[2];
    pid_t pid;
    char buffer[100];   // stores the message recieved by the parent 
    ssize_t n;          // number of bytes read

    if (pipe(pfd) < 0) {
        printf("Error creating the pipe\n");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        printf("Error while forking\n");
        exit(1);
    }

    if (pid == 0) {
        // close the reading end 
        close(pfd[0]);

        // redirect stdout (1) to the pipe
        // printf() will write now to the pipe
        if (dup2(pfd[1], 1) < 0) {
            printf("Error at dup2\n");
            exit(1);
        }

        // close the original writing descriptor
        close(pfd[1]);

        // send a message
        printf("Hello from the child process!\n");

        // flush the output buffer before exiting
        fflush(stdout);

        exit(0);
    } 

    else {
        // close the writing end
        close(pfd[1]);

        // read the message from the pipe
        n = read(pfd[0], buffer, sizeof(buffer) - 1);

        if (n < 0) {
            printf("Error while reading the message\n");
            close(pfd[0]);
            exit(1);
        }

        // add the string terminator 
        // read() doesn't automatically add '\0'
        buffer[n] = '\0';

        printf("Parent recieved: %s", buffer);

        // close the reading end
        close(pfd[0]);

        // wit for the chile to finish
        wait(NULL);

        return 0;
    }
}