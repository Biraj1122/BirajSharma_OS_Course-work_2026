#include <stdio.h>

int main(void)
{
    const int pages[] = {7, 0, 1, 2, 0, 3, 0, 4};

    int frame[3] = {-1, -1, -1};

    int next = 0;
    int faults = 0;
    int hits = 0;

    int n = sizeof(pages) / sizeof(pages[0]);

    printf("FIFO Page Replacement\n");
    printf("Physical frames: 3\n\n");

    printf("Page   F1  F2  F3   Result\n");

    for (int i = 0; i < n; i++)
    {
        int hit = 0;

        for (int j = 0; j < 3; j++)
        {
            if (frame[j] == pages[i])
            {
                hit = 1;
                break;
            }
        }

        if (!hit)
        {
            frame[next] = pages[i];

            next = (next + 1) % 3;

            faults++;
        }
        else
        {
            hits++;
        }

        printf("%4d ", pages[i]);

        for (int j = 0; j < 3; j++)
        {
            if (frame[j] == -1)
                printf("   -");
            else
                printf("%4d", frame[j]);
        }

        printf("   %s\n", hit ? "Hit" : "Fault");
    }

    printf("\nSimulation Summary\n");
    printf("Total references: %d\n", n);
    printf("Page faults: %d\n", faults);
    printf("Page hits: %d\n", hits);

    printf("Fault rate: %.2f%%\n",
           100.0 * faults / n);

    printf("Hit rate: %.2f%%\n",
           100.0 * hits / n);

    return 0;
}
