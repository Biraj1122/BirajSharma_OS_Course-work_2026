#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define THREAD_COUNT 2
#define ITERATIONS 100000

int counter = 0;

void *increment(void *arg)
{
    (void)arg;

    for (int i = 0; i < ITERATIONS; i++)
    {
        counter++;
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++)
    {
        int result = pthread_create(
            &threads[i], NULL, increment, NULL);

        if (result != 0)
        {
            fprintf(stderr, "Creation failed: %s\n",
                    strerror(result));
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++)
    {
        int result = pthread_join(threads[i], NULL);

        if (result != 0)
        {
            fprintf(stderr, "Join failed: %s\n",
                    strerror(result));
            return EXIT_FAILURE;
        }
    }

    int expected = THREAD_COUNT * ITERATIONS;

    printf("Threads: %d\n", THREAD_COUNT);
    printf("Iterations per thread: %d\n", ITERATIONS);
    printf("Expected counter: %d\n", expected);
    printf("Actual counter: %d\n", counter);
    printf("Difference: %d\n", expected - counter);

    return EXIT_SUCCESS;
}
