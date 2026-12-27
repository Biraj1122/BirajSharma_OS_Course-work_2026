#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    printf("Original process PID: %ld\n", (long)getpid());
    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return EXIT_FAILURE;
    }

    if (pid == 0)
    {
        printf("\nI am the child\n");
        printf("Child PID: %ld\n", (long)getpid());
        printf("Parent PID: %ld\n", (long)getppid());
        printf("fork() return value: %ld\n", (long)pid);

        return EXIT_SUCCESS;
    }
    else
    {
        if (wait(NULL) == -1)
        {
            perror("Wait failed");
            return EXIT_FAILURE;
        }

        printf("\nI am the parent\n");
        printf("Parent PID: %ld\n", (long)getpid());
        printf("Child PID: %ld\n", (long)pid);
        printf("fork() return value: %ld\n", (long)pid);
    }

    return EXIT_SUCCESS;
}
