#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

void *calculate_square(void *arg)
{
    int number = *(int *)arg;

    long long *result = malloc(sizeof(long long));

    if (result == NULL)
    {
        return NULL;
    }

    *result = (long long)number * number;

    printf("Worker thread ID: %lu\n",
           (unsigned long)pthread_self());

    printf("Received argument: %d\n", number);
    printf("Square calculated: %lld\n", *result);

    return result;
}

int main(void)
{
    pthread_t thread;
    int number;
    void *returned_value;

    printf("Enter an integer: ");
    fflush(stdout);

    if (scanf("%d", &number) != 1)
    {
        printf("Invalid input.\n");
        return EXIT_FAILURE;
    }

    int status = pthread_create(
        &thread, NULL, calculate_square, &number);

    if (status != 0)
    {
        fprintf(stderr, "Creation failed: %s\n",
                strerror(status));
        return EXIT_FAILURE;
    }

    status = pthread_join(thread, &returned_value);

    if (status != 0)
    {
        fprintf(stderr, "Join failed: %s\n",
                strerror(status));
        return EXIT_FAILURE;
    }

    if (returned_value == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    long long *result = returned_value;

    printf("Main thread received: %lld\n", *result);

    free(result);

    return EXIT_SUCCESS;
}
