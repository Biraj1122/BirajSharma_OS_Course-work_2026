#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    int x = 10;

    printf("Before fork()\n");
    printf("Original PID: %ld\n", (long)getpid());
    printf("Initial value of x: %d\n", x);
    printf("Virtual address of x: %p\n", (void *)&x);
    fflush(stdout);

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
        printf("Value before modification: %d\n", x);

        x = 20;

        printf("Value after modification: %d\n", x);
        printf("Virtual address of x: %p\n", (void *)&x);

        return EXIT_SUCCESS;
    }
    else
    {
        if (wait(NULL) == -1)
        {
            perror("Wait failed");
            return EXIT_FAILURE;
        }

        printf("\nPARENT PROCESS\n");
        printf("Parent PID: %ld\n", (long)getpid());
        printf("Value after child execution: %d\n", x);
        printf("Virtual address of x: %p\n", (void *)&x);
    }

    return EXIT_SUCCESS;
}
