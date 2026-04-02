#include <stdio.h>

int main() {
    int n, b[20], i, j, sb[20], c[20][20], x;
    int block_used[100] = {0}; // Track used blocks

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

        printf("\nEnter starting block of File %d: ", i + 1);
        scanf("%d", &sb[i]);

        printf("Enter number of blocks occupied by File %d: ", i + 1);
        scanf("%d", &b[i]);

        while (1) {   // keep asking until valid
            int valid = 1;

            printf("Enter blocks of File %d: ", i + 1);
            for (j = 0; j < b[i]; j++)
                scanf("%d", &c[i][j]);

            // Check if blocks already used
            for (j = 0; j < b[i]; j++) {
                if (block_used[c[i][j]] == 1) {   // ✅ use c[i][j]
                    valid = 0;
                    break;
                }
            }

            if (valid)
                break;
            else
                printf("Some blocks already allocated! Enter different blocks.\n");
        }

        // Mark blocks as used
        for (j = 0; j < b[i]; j++)
            block_used[c[i][j]] = 1;  // ✅ fixed
    }

    printf("\nFile\tIndex\tLength\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\n", i + 1, sb[i], b[i]);
    }

    printf("\nEnter file name (number): ");
    scanf("%d", &x);
    x--; // convert to index

    printf("\nFile name is: %d", x + 1);
    printf("\nIndex (starting block) is: %d", sb[x]);
    printf("\nBlocks occupied are: ");

    for (j = 0; j < b[x]; j++)
        printf("%3d", c[x][j]);

    printf("\n");
    return 0;
}
