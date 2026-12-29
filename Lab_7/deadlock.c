#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

pthread_mutex_t tool[2] = {
    PTHREAD_MUTEX_INITIALIZER,
    PTHREAD_MUTEX_INITIALIZER
};

pthread_barrier_t ready;

const char *name[] = {"welder", "brush"};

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
    int first = *(int *)arg;
    int second = 1 - first;
    char id = 'A' + first;

    check(pthread_mutex_lock(&tool[first]));

    printf("Arm %c holds the %s.\n",
           id, name[first]);

    int result = pthread_barrier_wait(&ready);

    if (result != PTHREAD_BARRIER_SERIAL_THREAD)
        check(result);

    printf("Arm %c requests the %s.\n",
           id, name[second]);

    check(pthread_mutex_lock(&tool[second]));

    printf("Arm %c acquired both tools.\n", id);

    check(pthread_mutex_unlock(&tool[second]));
    check(pthread_mutex_unlock(&tool[first]));

    return NULL;
}

int main(void)
{
    pthread_t threads[2];
    int ids[] = {0, 1};

    setvbuf(stdout, NULL, _IONBF, 0);

    check(pthread_barrier_init(&ready, NULL, 2));

    for (int i = 0; i < 2; i++)
        check(pthread_create(&threads[i], NULL,
                             arm, &ids[i]));

    for (int i = 0; i < 2; i++)
        check(pthread_join(threads[i], NULL));

    check(pthread_barrier_destroy(&ready));

    return 0;
}
