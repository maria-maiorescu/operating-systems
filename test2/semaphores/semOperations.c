/*
 * System V Semaphore Operations
 * Defines three helper functions to initialize a semaphore,
 * decrease its value (DOWN), and increase its value (UP).
 * These functions use semctl() and semop().
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// inititalize the semaphore with a given value
int sem_int(int semid, int val) {
    return semctl(semid, 0, SETVAL, val);
}

// DOWN: decrease semaphore value
int sem_down(int semid, int val) {
    struct sembuf op;

    op.sem_num = 0;     // first semaphore in the set
    op.sem_op = -val;   // decrease by val
    op.sem_flg = 0;     // no special flags

    return semop(semid, &op, 1);    // perform one operation
}

// UP: increase semaphore value
int sem_up(int semid, int val) {
    struct sembuf op;

    op.sem_num = 0;     // first semaphore in the set
    op.sem_op = val;    // increase by val
    op.sem_flg = 0;     // no special flags;

    return semop(semid, &op, 1);
}

int main() {
    // create a set containing one semaphore
    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);

    if (semid == -1) {
        perror("semget");
        return 1;
    }

    // init the semaphore to 1
    sem_int(semid, 1);
    printf("Semaphore initialized to 1\n");

    // down: semaphore becomes 0
    sem_down(semid, 1);
    printf("DOWN: sempahore decreased to 0\n");

    // critical section (protected area)
    printf("Inside critical section!\n");

    // UP: semaphore becomes 1 again
    sem_up(semid, 1);
    printf("UP: sempahore increased to 1\n");

    //remove the smaphore set
    semctl(semid, 0, IPC_RMID);
    printf("Semaphore removed!\n");

    return 0;
}