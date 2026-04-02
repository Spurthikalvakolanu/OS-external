#include <stdio.h>

int main() {
    int n, i, j, b[20], sb[20], t[20], x, c[20][20];
    int blocksused[100] = {0};

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter blocks occupied by file %d: ", i + 1);
        scanf("%d", &b[i]);

        while (1) {
            int valid = 1;

            printf("Enter starting block for file %d: ", i + 1);
            scanf("%d", &sb[i]);           // ✅ & added

            // check if required blocks are free
            for (j = 0; j < b[i]; j++) {   // ✅ j < b[i], not j < n
                if (blocksused[sb[i] + j] == 1) {
                    valid = 0;
                    break;
                }
            }

            if (valid) {
                break;                     // ✅ semicolon added
            } else {
                printf("Some blocks are already allocated, can't allocate.\n");
            }
        }

        t[i] = sb[i];

        for (j = 0; j < b[i]; j++) {
            c[i][j] = sb[i] + j;
            blocksused[c[i][j]] = 1;       // ✅ = instead of ==
        }
    }

    printf("\nFilename\tStart block\tBlocks occupied\n");
    for (i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\n", i + 1, t[i], b[i]);
    }

    printf("\nEnter the file name (number) to display its details: ");
    scanf("%d", &x);

    printf("\nFile Name: %d", x);
    printf("\nLength: %d", b[x - 1]);
    printf("\nBlocks occupied: ");

    for (i = 0; i < b[x - 1]; i++) {       // ✅ i is declared above
        printf("%4d", c[x - 1][i]);
    }

    printf("\n");

    return 0;
}
