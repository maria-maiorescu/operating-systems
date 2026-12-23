
#include <stdio.h>      // printf(), fprintf(), fdopen(), fscanf()
#include <stdlib.h>     // exit()
#include <unistd.h>     // pipe(), fork(), dup2(), execlp(), close()
#include <sys/wait.h>   // wait()

int main() {
    int pfd[2];         // Pipe descriptors: 0 = read, 1 = write
    pid_t pid;          // Stores the result of fork()
    FILE *stream;       // File stream used by fscanf()
    char string[256];   // Buffer for reading text from the pipe

    // STEP 1: Create the pipe
    if (pipe(pfd) < 0) {
        perror("Error creating pipe");
        exit(1);
    }

    // STEP 2: Create the child process
    if ((pid = fork()) < 0) {
        perror("Error forking");
        exit(1);
    }

    if (pid == 0) {  // CHILD PROCESS
    
        // STEP 3: Close the reading end
        // The child will only send data to the parent
        close(pfd[0]);

        // STEP 4: Redirect standard output (1) to the pipe
        // Anything written to stdout will enter the pipe
        if (dup2(pfd[1], 1) < 0) {
            perror("Error at dup2");
            exit(1);
        }

        // STEP 5: Close the original writing descriptor
        // stdout (1) now refers to the same pipe end
        close(pfd[1]);

        // STEP 6: Replace the child with the "ls -l" program
        // Its output goes into the pipe, not the terminal
        execlp("ls", "ls", "-l", NULL);

        // This runs ONLY if execlp() fails
        perror("Error at exec");
        exit(1);
    }

    else { // PARENT PROCESS
    
        // STEP 7: Close the writing end
        // The parent only reads from the pipe
        close(pfd[1]);

        // STEP 8: Convert the pipe descriptor into a FILE stream
        // This allows us to use fscanf() instead of read()
        stream = fdopen(pfd[0], "r");

        if (stream == NULL) {
            perror("Error at fdopen");
            close(pfd[0]);
            exit(1);
        }

        // STEP 9: Read words from the pipe until EOF
        // EOF occurs when the child finishes and closes stdout
        while (fscanf(stream, "%255s", string) == 1) {
            printf("Parent received: %s\n", string);
        }

        // STEP 10: Close the stream
        // fclose() also closes the underlying pipe descriptor
        fclose(stream);

        // STEP 11: Wait for the child to finish
        wait(NULL);

        exit(0);
    }
}
