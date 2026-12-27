#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return EXIT_FAILURE;
    }

    if (pid == 0)
    {
        printf("\nCHILD PROCESS\n");
        printf("Child PID: %ld\n", (long)getpid());
        printf("Parent PID: %ld\n", (long)getppid());
        printf("Child sleeping for 5 seconds...\n");

        sleep(5);

        printf("Child terminating.\n");
        return EXIT_SUCCESS;
    }
    else
    {
        printf("\nPARENT PROCESS\n");
        printf("Parent PID: %ld\n", (long)getpid());
        printf("Child PID: %ld\n", (long)pid);
        printf("Parent sleeping without wait().\n");

        sleep(30);

        printf("Parent terminating.\n");
    }

    return EXIT_SUCCESS;
}
