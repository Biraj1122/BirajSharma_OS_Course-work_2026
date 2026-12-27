#include <stdio.h>
#include <unistd.h>

int main(void)
{
    int number;

    printf("Process ID (PID): %ld\n", (long)getpid());
    printf("Parent Process ID (PPID): %ld\n", (long)getppid());

    printf("Enter a number: ");
    fflush(stdout);

    if (scanf("%d", &number) != 1)
    {
        printf("Invalid input\n");
        return 1;
    }

    if (number > 0)
    {
        printf("Success\n");
        return 0;
    }
    else if (number < 0)
    {
        printf("Failure\n");
        return 1;
    }
    else
    {
        printf("Zero is neither positive nor negative\n");
        return 1;
    }
}
