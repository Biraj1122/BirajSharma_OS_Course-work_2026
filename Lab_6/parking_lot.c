#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define SPACES 3
#define CARS 5

sem_t parking;
sem_t ready;
sem_t leave;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

int occupied = 0;
int peak = 0;
int completed = 0;
int waited = 0;

void check(int error)
{
    if (error != 0)
    {
        fprintf(stderr, "Thread error: %s\n", strerror(error));
        exit(EXIT_FAILURE);
    }
}

void wait_sem(sem_t *s)
{
    while (sem_wait(s) == -1)
    {
        if (errno != EINTR)
        {
            perror("sem_wait");
            exit(EXIT_FAILURE);
        }
    }
}

void signal_sem(sem_t *s)
{
    if (sem_post(s) == -1)
    {
        perror("sem_post");
        exit(EXIT_FAILURE);
    }
}

void *car(void *arg)
{
    int id = *(int *)arg;

    printf("Car %d arrived.\n", id);

    if (id <= SPACES)
    {
        wait_sem(&parking);
    }
    else
    {
        if (sem_trywait(&parking) == -1)
        {
            if (errno != EAGAIN)
            {
                perror("sem_trywait");
                exit(EXIT_FAILURE);
            }

            check(pthread_mutex_lock(&lock));

            waited++;
            printf("Car %d waiting: parking full.\n", id);

            check(pthread_mutex_unlock(&lock));

            signal_sem(&ready);
            wait_sem(&parking);
        }
        else
        {
            signal_sem(&ready);
        }
    }

    check(pthread_mutex_lock(&lock));

    occupied++;

    if (occupied > peak)
        peak = occupied;

    printf("Car %d parked. Occupancy: %d/%d\n",
           id, occupied, SPACES);

    check(pthread_mutex_unlock(&lock));

    if (id <= SPACES)
    {
        signal_sem(&ready);
        wait_sem(&leave);
    }

    sleep(2);

    check(pthread_mutex_lock(&lock));

    occupied--;
    completed++;

    printf("Car %d departed. Occupancy: %d/%d\n",
           id, occupied, SPACES);

    signal_sem(&parking);

    check(pthread_mutex_unlock(&lock));

    return NULL;
}

int main(void)
{
    pthread_t threads[CARS];
    int ids[CARS];

    if (sem_init(&parking, 0, SPACES) == -1 ||
        sem_init(&ready, 0, 0) == -1 ||
        sem_init(&leave, 0, 0) == -1)
    {
        perror("sem_init");
        return EXIT_FAILURE;
    }

    printf("Parking Lot Simulation\n");
    printf("Available spaces: %d\n", SPACES);
    printf("Total cars: %d\n\n", CARS);

    for (int i = 0; i < CARS; i++)
    {
        ids[i] = i + 1;

        check(pthread_create(&threads[i], NULL,
                             car, &ids[i]));

        wait_sem(&ready);
    }

    for (int i = 0; i < SPACES; i++)
        signal_sem(&leave);

    for (int i = 0; i < CARS; i++)
        check(pthread_join(threads[i], NULL));

    printf("\nSimulation Summary\n");
    printf("Maximum occupancy: %d\n", peak);
    printf("Cars required to wait: %d\n", waited);
    printf("Cars completed: %d\n", completed);
    printf("Final occupancy: %d\n", occupied);

    int passed = (peak == SPACES &&
                  waited == CARS - SPACES &&
                  completed == CARS &&
                  occupied == 0);

    printf("Validation: %s\n", passed ? "PASS" : "FAIL");

    sem_destroy(&parking);
    sem_destroy(&ready);
    sem_destroy(&leave);

    check(pthread_mutex_destroy(&lock));

    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
