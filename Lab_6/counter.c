#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define ITERATIONS 1000000

int counter = 0;

#ifdef USE_MUTEX
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#endif

void check(int error)
{
    if (error != 0)
    {
        fprintf(stderr, "Thread error: %s\n", strerror(error));
        exit(EXIT_FAILURE);
    }
}

void *increment(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
#ifdef USE_MUTEX
        pthread_mutex_lock(&lock);
#endif

        counter++;

#ifdef USE_MUTEX
        pthread_mutex_unlock(&lock);
#endif
    }

    return NULL;
}

int main(void)
{
    pthread_t thread1, thread2;

    check(pthread_create(&thread1, NULL, increment, NULL));
    check(pthread_create(&thread2, NULL, increment, NULL));

    check(pthread_join(thread1, NULL));
    check(pthread_join(thread2, NULL));

#ifdef USE_MUTEX
    check(pthread_mutex_destroy(&lock));
    printf("Method: Mutex Protected\n");
#else
    printf("Method: Without Mutex\n");
#endif

    printf("Expected counter: %d\n", 2 * ITERATIONS);
    printf("Actual counter: %d\n", counter);
    printf("Difference: %d\n", 2 * ITERATIONS - counter);

    return 0;
}
