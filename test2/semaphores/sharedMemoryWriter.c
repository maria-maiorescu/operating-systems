/*
 * Shared Memory - Parent and Child
 * The child adds 5 to a shared integer.
 * The parent prints the updated value.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    // create shared memory for one integer
    int shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0600);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    // attach shared memory
    int *number = shmat(shmid, NULL, 0);

    if (number == (void *)-1) {
        perror("shmat");

        // remove the shared memory segment
        shmctl(shmid, IPC_RMID, NULL); 

        return 1;
    }

    // initialize the shared integer
    *number = 10;

    // create a child process
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");

        // detach shared memory
        shmdt(number);
        
        // remove shared memory
        shmctl(shmid, IPC_RMID, NULL);

        return 1;
    }

    if (pid == 0) {
        *number = *number + 5;   // 10 + 5 = 15

        printf("Child: number = %d\n", *number);

        fflush(stdout);

        shmdt(number);

        _exit(0);

    } else {
        waitpid(pid, NULL, 0);

        printf("Parent: number = %d\n", *number);

        // cleanup
        shmdt(number);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}