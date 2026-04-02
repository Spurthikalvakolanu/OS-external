#include <stdio.h>

int main() {
    int n, m;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int count = 0;
    int alloc[10][10], max[10][10], need[10][10];
    int avail[10], finish[10], safeseq[10];

    printf("\nEnter allocation matrix\n");
    for (int i = 0; i < n; i++) {              // FIXED: ; instead of ,
        for (int j = 0; j < m; j++) {          // FIXED: j < m instead of i < m
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("\nEnter maximum matrix\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("\nEnter number of available instances for each resource: ");
    for (int j = 0; j < m; j++) {
        scanf("%d", &avail[j]);
    }

    printf("\nNeed matrix:\n");
    for (int i = 0; i < n; i++) {              // FIXED: ; added
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
            printf("%d ", need[i][j]);         // added space for readability
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        finish[i] = 0;
    }

    while (count < n) {
        int found = 0;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int canallocate = 1;

                for (int j = 0; j < m; j++) {
                    // FIXED: should be >, not >=
                    if (need[i][j] > avail[j]) {
                        canallocate = 0;
                        break;
                    }
                }

                if (canallocate) {
                    for (int k = 0; k < m; k++) {
                        avail[k] += alloc[i][k];
                    }
                    safeseq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found) {
            printf("\nNot in safe state!\n");
            return 0;
        }
    }

    printf("\nSystem is in safe state\n");

    printf("\nSafe sequence is: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", safeseq[i]);           // nicer: show P0, P1, etc.
    printf("\n");

    printf("\nResources available after execution:\n");
    for (int j = 0; j < m; j++)
        printf("Resource %d: %d\n", j, avail[j]);

    return 0;
}
