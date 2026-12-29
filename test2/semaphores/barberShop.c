
/*
 * THE SLEEPING BARBER PROBLEM
 *
 * 1 barber
 * 5 waiting chairs
 * 12 customers
 *
 * Every customer and the barber are separate processes.
 *
 * IPC = Inter-Process Communication
 * SHM = Shared Memory
 * SEM = Semaphore
 */

#include <stdio.h>
#include <stdlib.h>     // exit()
#include <unistd.h>     // fork(), sleep(), _exit()
#include <sys/wait.h>   // wait()
#include <sys/ipc.h>    // IPC_PRIVATE
#include <sys/shm.h>    // Shared memory functions
#include <sys/sem.h>    // Semaphore functions

#define CHAIRS 5
#define CUSTOMERS 12

// Positions in the semaphore set
#define CUSTOMER_SEM 0  // Counts customers needing service
#define MUTEX_SEM 1     // Protects shared information
#define DONE_SEM(i) (2 + (i)) // Completion for customer i

// Information shared between all processes
struct Shop {
    int waiting;             // Occupied waiting chairs (0 to 5)
    int busy;                // 0 = barber idle, 1 = busy
    int direct_customer;     // Customer going directly to barber
    int queue[CHAIRS];       // IDs of waiting customers
    int head;                // Next customer in the queue
    int tail;                // Next free queue position
    int closed;              // 1 = shop is closing
};

// Helper function for semaphore DOWN / UP
void change_semaphore(int semid, int number, int value) {

    struct sembuf operation;

    operation.sem_num = number; // Which semaphore
    operation.sem_op = value;   // -1 = DOWN, +1 = UP
    operation.sem_flg = 0;      // No special flags

    if (semop(semid, &operation, 1) == -1) {
        perror("semop");
        exit(1);
    }
}

int main() {

    // STEP 1: CREATE SHARED MEMORY AND SEMAPHORES

    // SHM ID = Shared Memory Identifier
    int shmid = shmget(IPC_PRIVATE, sizeof(struct Shop),
                       IPC_CREAT | 0600);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    // Attach the shared memory
    struct Shop *shop = shmat(shmid, NULL, 0);

    if (shop == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Initialize the shared barbershop information
    shop->waiting = 0;
    shop->busy = 0;
    shop->direct_customer = -1; // -1 means nobody
    shop->head = 0;
    shop->tail = 0;
    shop->closed = 0;

    // Create 2 general semaphores and one for each customer
    // Each customer needs their own completion signal
    int semid = semget(IPC_PRIVATE, 2 + CUSTOMERS,
                       IPC_CREAT | 0600);

    if (semid == -1) {
        perror("semget");
        shmdt(shop);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // No customers initially
    if (semctl(semid, CUSTOMER_SEM, SETVAL, 0) == -1 ||
        semctl(semid, MUTEX_SEM, SETVAL, 1) == -1) {
        perror("semctl");
        shmdt(shop);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        return 1;
    }

    // Each customer starts with completion semaphore = 0
    for (int i = 0; i < CUSTOMERS; i++) {
        if (semctl(semid, DONE_SEM(i), SETVAL, 0) == -1) {
            perror("semctl customer");
            shmdt(shop);
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
            return 1;
        }
    }

    printf("Barbershop opened! Waiting chairs: %d\n", CHAIRS);
    fflush(stdout);


    // STEP 2: CREATE THE BARBER PROCESS

    pid_t barber_pid = fork();

    if (barber_pid == -1) {
        perror("fork barber");
        shmdt(shop);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        return 1;
    }

    if (barber_pid == 0) {

        // CHILD PROCESS = BARBER

        while (1) {

            // STEP 6: SLEEP WHEN THERE ARE NO CUSTOMERS

            printf("Barber: Waiting for a customer...\n");
            fflush(stdout);

            // DOWN: blocks when CUSTOMER_SEM = 0
            change_semaphore(semid, CUSTOMER_SEM, -1);


            // STEP 4: PROTECT SHARED INFORMATION

            // Lock the shared barbershop state
            change_semaphore(semid, MUTEX_SEM, -1);

            // Exit after the manager closes the shop
            if (shop->closed &&
                shop->waiting == 0 &&
                shop->direct_customer == -1) {

                change_semaphore(semid, MUTEX_SEM, +1);
                break;
            }

            int customer;

            // STEP 7: SELECT AND SERVE ONE CUSTOMER

            if (shop->direct_customer != -1) {

                // Barber was idle when this customer arrived
                // Customer goes directly to the barber
                customer = shop->direct_customer;
                shop->direct_customer = -1;

            } else {

                // Take the next customer from the waiting queue
                customer = shop->queue[shop->head];

                // Circular queue: return to 0 after last chair
                shop->head = (shop->head + 1) % CHAIRS;

                // Customer leaves waiting room
                shop->waiting--;
            }

            // The barber is now serving someone
            shop->busy = 1;

            printf("Barber: Serving customer %d. Waiting = %d\n",
                   customer + 1, shop->waiting);
            fflush(stdout);

            // Unlock shared information
            change_semaphore(semid, MUTEX_SEM, +1);

            // Only the barber process performs shaving
            printf("Barber: Shaving customer %d...\n",
                   customer + 1);
            fflush(stdout);

            sleep(2); // Simulate shaving duration

            printf("Barber: Finished shaving customer %d!\n",
                   customer + 1);
            fflush(stdout);

            // Notify exactly the customer who was served
            change_semaphore(semid, DONE_SEM(customer), +1);

            // Update barber status safely
            change_semaphore(semid, MUTEX_SEM, -1);

            // Become idle only if nobody is waiting
            if (shop->waiting == 0) {
                shop->busy = 0;
            }

            change_semaphore(semid, MUTEX_SEM, +1);
        }

        printf("Barber: No more customers. Going home!\n");
        fflush(stdout);

        shmdt(shop);
        _exit(0);
    }


    // STEP 3: CREATE CUSTOMER PROCESSES

    // PARENT PROCESS = MANAGER
    int created = 0;

    for (int i = 0; i < CUSTOMERS; i++) {

        pid_t customer_pid = fork();

        if (customer_pid == -1) {
            perror("fork customer");
            break;
        }

        if (customer_pid == 0) {

            // CHILD PROCESS = CUSTOMER

            printf("Customer %d: Arrived!\n", i + 1);
            fflush(stdout);


            // STEP 4: LOCK SHARED INFORMATION

            change_semaphore(semid, MUTEX_SEM, -1);


            // STEP 5: HANDLE CUSTOMER ARRIVAL

            int accepted = 0;

            if (shop->busy == 0) {

                // Barber is idle: wake him and go directly
                shop->busy = 1;
                shop->direct_customer = i;
                accepted = 1;

                printf("Customer %d: Barber is sleeping. "
                       "Waking him up!\n", i + 1);

            } else if (shop->waiting < CHAIRS) {

                // Barber is busy, but a waiting chair is free
                shop->queue[shop->tail] = i;

                // Move to next queue position
                shop->tail = (shop->tail + 1) % CHAIRS;

                shop->waiting++;
                accepted = 1;

                printf("Customer %d: Taking a waiting chair. "
                       "Waiting = %d\n", i + 1, shop->waiting);

            } else {

                // Barber is busy and all five chairs are full
                printf("Customer %d: No free chairs! "
                       "Leaving unsatisfied.\n", i + 1);
            }

            fflush(stdout);

            if (accepted) {

                // UP: announce one customer to the barber
                change_semaphore(semid, CUSTOMER_SEM, +1);
            }

            // Release the mutex
            change_semaphore(semid, MUTEX_SEM, +1);

            if (accepted) {

                // DOWN: wait for THIS customer's shaving
                // to be completed
                change_semaphore(semid, DONE_SEM(i), -1);

                printf("Customer %d: Shaved! Leaving happy.\n",
                       i + 1);
                fflush(stdout);
            }

            // Customer finishes
            shmdt(shop);
            _exit(0);
        }

        created++;

        // Customers arrive at different times
        // Every third arrival happens after a short pause
        if ((i + 1) % 3 == 0) {
            sleep(1);
        }
    }


    // STEP 8: WAIT FOR CUSTOMERS AND CLEAN UP

    // Wait for every created customer process
    for (int i = 0; i < created; i++) {
        wait(NULL);
    }

    // Tell the barber that no more customers will arrive
    change_semaphore(semid, MUTEX_SEM, -1);

    shop->closed = 1;

    change_semaphore(semid, MUTEX_SEM, +1);

    // Wake the barber so he can check the closed flag
    change_semaphore(semid, CUSTOMER_SEM, +1);

    // Wait until the barber exits
    waitpid(barber_pid, NULL, 0);

    printf("Manager: All customers finished.\n");
    printf("Manager: Closing the barbershop.\n");

    // Detach and remove shared memory
    shmdt(shop);
    shmctl(shmid, IPC_RMID, NULL);

    // Remove all semaphores
    semctl(semid, 0, IPC_RMID);

    return 0;
}
