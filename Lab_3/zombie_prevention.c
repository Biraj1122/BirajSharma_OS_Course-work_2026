#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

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
        printf("Parent waiting for child termination.\n");

        pid_t collected = wait(NULL);

        if (collected == -1)
        {
            perror("Wait failed");
            return EXIT_FAILURE;
        }

        printf("Child PID %ld successfully reaped.\n",
               (long)collected);

        printf("Parent remains active for observation.\n");

        sleep(25);

        printf("Parent terminating.\n");
    }

    return EXIT_SUCCESS;
}
