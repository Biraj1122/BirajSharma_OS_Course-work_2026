#include <stdio.h>

#define N 3
#define R 3

int alloc[N][R], need[N][R];
int done[N], order[N];

int search(int depth, int work[R])
{
    if (depth == N) {
        printf("Safe sequence: P%d -> P%d -> P%d\n",
               order[0], order[1], order[2]);
        return 1;
    }

    int count = 0;
    for (int i = 0; i < N; i++) {
        if (done[i]) continue;

        int fits = 1;
        for (int j = 0; j < R; j++)
            if (need[i][j] > work[j]) fits = 0;
        if (!fits) continue;

        int next[R];
        for (int j = 0; j < R; j++)
            next[j] = work[j] + alloc[i][j];

        done[i] = 1;
        order[depth] = i + 1;
        count += search(depth + 1, next);
        done[i] = 0;
    }
    return count;
}

int main(void)
{
    const int total[R] = {10, 5, 7};
    int available[R];
    for (int j = 0; j < R; j++) available[j] = total[j];
    char line[256], extra;
    FILE *f = fopen("bankers_input.csv", "r");
    if (!f) {
        perror("bankers_input.csv");
        return 1;
    }

    if (!fgets(line, sizeof line, f)) goto invalid;
    for (int i = 0; i < N; i++) {
        int id, max[R];
        if (!fgets(line, sizeof line, f) ||
            sscanf(line, "P%2d,%3d,%3d,%3d,%3d,%3d,%3d %c",
                   &id, &alloc[i][0], &alloc[i][1], &alloc[i][2],
                   &max[0], &max[1], &max[2], &extra) != 7 ||
            id != i + 1) goto invalid;

        for (int j = 0; j < R; j++) {
            if (alloc[i][j] < 0 || max[j] < alloc[i][j] ||
                max[j] > total[j]) goto invalid;
            need[i][j] = max[j] - alloc[i][j];
            available[j] -= alloc[i][j];
        }
    }
    if (fscanf(f, " %c", &extra) == 1 || ferror(f)) goto invalid;
    for (int j = 0; j < R; j++) {
        if (available[j] < 0) goto invalid;
    }
    fclose(f);

    printf("Available: (%d, %d, %d)\n",
           available[0], available[1], available[2]);
    puts("Need matrix     R1  R2  R3");
    for (int i = 0; i < N; i++)
        printf("P%d            %4d%4d%4d\n",
               i + 1, need[i][0], need[i][1], need[i][2]);

    int count = search(0, available);
    printf("Safe sequences found: %d\n", count);
    printf("System state: %s\n", count ? "SAFE" : "UNSAFE");
    return 0;

invalid:
    fclose(f);
    fprintf(stderr, "Check CSV rows, process order and resource limits.\n");
    return 1;
}
