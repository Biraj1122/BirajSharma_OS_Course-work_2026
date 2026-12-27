#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("I am starting...\n");
    printf("Process ID: %ld\n", (long)getpid());
    fflush(stdout);

    for (int i = 0; i < 30; i++)
    {
        sleep(1);
    }

    printf("I am finished.\n");

    return 0;
}
