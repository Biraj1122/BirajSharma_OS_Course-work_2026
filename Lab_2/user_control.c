#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    char choice[32];

    printf("Process ID (PID): %ld\n", (long)getpid());
    printf("Do you want to continue? (1 for Yes, 0 for No): ");
    fflush(stdout);

    if (fgets(choice, sizeof(choice), stdin) == NULL)
    {
        printf("Input error\n");
        return 1;
    }

    choice[strcspn(choice, "\n")] = '\0';

    if (strcmp(choice, "1") == 0)
    {
        printf("Continuing for 5 seconds...\n");
        sleep(5);
        printf("Process completed successfully.\n");
        return 0;
    }
    else if (strcmp(choice, "0") == 0)
    {
        printf("Exiting...\n");
        return 1;
    }
    else
    {
        printf("Invalid input. Enter 1 or 0.\n");
        return 1;
    }
}
