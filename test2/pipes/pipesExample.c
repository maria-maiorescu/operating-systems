
#include <stdio.h>      // printf(), perror()
#include <stdlib.h>     // exit()
#include <unistd.h>     // pipe(), fork(), read(), write(), close()
#include <string.h>     // strlen()
#include <sys/wait.h>   // wait()

int main() {
    int pfd[2];         // Array containing the two pipe descriptors
    pid_t pid;          // Stores the result of fork()

    char buff[100];     // Buffer used to receive data
    int len;            // Number of bytes to send/read

    // STEP 1: Create the pipe
    // pfd[0] = reading end
    // pfd[1] = writing end

    if (pipe(pfd) < 0) {
        printf("Error creating pipe\n");
        exit(1);
    }

    // STEP 2: Create a child process using fork()
    // fork() returns:
    // -1 -> error
    //  0 -> we are in the child process
    // > 0 -> we are in the parent process

    if ((pid = fork()) < 0) {
        printf("Error forking\n");
        exit(1);
    }

    // CHILD PROCESS
    if (pid == 0) {

        // STEP 3: Close the reading end
        // The child only WRITES to the pipe
        close(pfd[0]);

        // STEP 4: Prepare the message to send
        char message[] = "Hello from the child process!";

        // Include '\0' so the parent receives a C string
        len = strlen(message) + 1;

        // STEP 5: Write the message into the pipe
        write(pfd[1], message, len);

        printf("Child: Message sent!\n");

        // STEP 6: Close the writing end
        // The child has finished sending data
        close(pfd[1]);

        exit(0);
    }

    // PARENT PROCESS
    else { 
    
        // STEP 7: Close the writing end
        // The parent only READS from the pipe
        close(pfd[1]);

        // STEP 8: Read the message from the pipe
        // sizeof(buff) specifies the maximum bytes to read
        len = read(pfd[0], buff, sizeof(buff));

        // STEP 9: Display the received message
        if (len > 0) {
            printf("Parent received: %s\n", buff);
        }

        // STEP 10: Close the reading end
        // The parent has finished receiving data
        close(pfd[0]);

        // STEP 11: Wait for the child to finish
        // Prevents the child from remaining a zombie process
        wait(NULL);

        exit(0);
    }
}
