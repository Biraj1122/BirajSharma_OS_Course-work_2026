#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define THREAD_COUNT 3

void *render_video(void *arg)
{
    int id = *(int *)arg;

    const char *tasks[] = {
        "Rendering opening sequence",
        "Rendering main sequence",
        "Rendering closing sequence"
    };

    printf("Thread %d | ID: %lu | %s\n",
           id + 1, (unsigned long)pthread_self(), tasks[id]);

    sleep(3);

    printf("Thread %d completed.\n", id + 1);

    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    int ids[THREAD_COUNT];

    printf("Main process PID: %ld\n", (long)getpid());
    printf("Creating three threads...\n\n");

    for (int i = 0; i < THREAD_COUNT; i++)
    {
        ids[i] = i;

        int result = pthread_create(
            &threads[i], NULL, render_video, &ids[i]);

        if (result != 0)
        {
            fprintf(stderr, "Thread creation failed: %s\n",
                    strerror(result));
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++)
    {
        int result = pthread_join(threads[i], NULL);

        if (result != 0)
        {
            fprintf(stderr, "Thread join failed: %s\n",
                    strerror(result));
            return EXIT_FAILURE;
        }
    }

    printf("\nAll threads joined successfully.\n");
    printf("Main thread terminating.\n");

    return EXIT_SUCCESS;
}
