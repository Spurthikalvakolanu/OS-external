#include <stdio.h>

int main() {
    int n, m;  // n = number of processes, m = number of resources

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[10][10], request[10][10];
    int total[10], avail[10], finish[10], safeSeq[10];

    int i, j, k, count = 0;

    // Input total resources
    printf("\nEnter total number of instances for each resource (%d values):\n", m);
    for (j = 0; j < m; j++)
        scanf("%d", &total[j]);

    // Allocation matrix
    printf("\nEnter Allocation Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Request matrix (remaining need)
    printf("\nEnter Request Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &request[i][j]);

    // Calculate available = total - allocated
    for (j = 0; j < m; j++) {
        int sum = 0;
        for (i = 0; i < n; i++)
            sum += alloc[i][j];
        avail[j] = total[j] - sum;
    }

    printf("\nAvailable Resources after allocation:\n");
    for (j = 0; j < m; j++)
        printf("Resource %d: %d\n", j, avail[j]);

    // Initially, no process is finished
    for (i = 0; i < n; i++)
        finish[i] = 0;

    // Deadlock detection logic
    while (count < n) {
        int found = 0;

        for (i = 0; i < n; i++) {
            if (finish[i] == 0) {

                int canAllocate = 1;
                for (j = 0; j < m; j++) {
                    if (request[i][j] > avail[j]) {
                        canAllocate = 0;
                        break;
                    }
                }

                if (canAllocate) {
                    for (k = 0; k < m; k++)
                        avail[k] += alloc[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (!found) {
            printf("\nDeadlock Detected!\n");
            return 0;
        }
    }

    printf("\nNo Deadlock found! System is safe.\n");

    printf("\nSafe Sequence: ");
    for (i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    printf("\nAvailable Resources after all processes finish:\n");
    for (j = 0; j < m; j++)
        printf("Resource %d: %d\n", j, avail[j]);

    return 0;
}
