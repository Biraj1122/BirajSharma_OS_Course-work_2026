#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

pthread_mutex_t welder = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t brush = PTHREAD_MUTEX_INITIALIZER;

pthread_barrier_t ready;

void check(int error)
{
    if (error)
    {
        fprintf(stderr, "%s\n", strerror(error));
        exit(EXIT_FAILURE);
    }
}

void *arm(void *arg)
{
    char id = *(char *)arg;

    printf("Arm %c ready to begin.\n", id);

    int result = pthread_barrier_wait(&ready);

    if (result != PTHREAD_BARRIER_SERIAL_THREAD)
        check(result);

    printf("Arm %c requests the welder.\n", id);

    check(pthread_mutex_lock(&welder));

    printf("Arm %c acquired the welder.\n", id);

    sleep(1);

    printf("Arm %c requests the brush.\n", id);

    check(pthread_mutex_lock(&brush));

    printf("Arm %c acquired the brush.\n", id);
    printf("Arm %c is working with both tools.\n", id);

    sleep(1);

    printf("Arm %c releasing the brush.\n", id);
    check(pthread_mutex_unlock(&brush));

    printf("Arm %c releasing the welder.\n", id);
    check(pthread_mutex_unlock(&welder));

    printf("Arm %c completed successfully.\n", id);

    return NULL;
}

int main(void)
{
    pthread_t threads[2];

    char ids[] = {'A', 'B'};

    setvbuf(stdout, NULL, _IONBF, 0);

    printf("Resource Ordering Simulation\n");
    printf("Lock order: Welder -> Brush\n\n");

    check(pthread_barrier_init(&ready, NULL, 2));

    for (int i = 0; i < 2; i++)
    {
        check(pthread_create(&threads[i], NULL,
                             arm, &ids[i]));
    }

    for (int i = 0; i < 2; i++)
    {
        check(pthread_join(threads[i], NULL));
    }

    check(pthread_mutex_destroy(&welder));
    check(pthread_mutex_destroy(&brush));
    check(pthread_barrier_destroy(&ready));

    printf("\nBoth robotic arms completed.\n");
    printf("Deadlock prevented successfully.\n");

    return 0;
}
