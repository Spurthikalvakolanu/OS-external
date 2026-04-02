#include <stdio.h>
#include <string.h>   // for strcmp

struct file {
    char fname[10];
    int start;        // starting block
    int nblocks;      // number of blocks
    int block[10];    // blocks used by the file
} f[10];

int main() {
    int n, i, j;
    int used[500] = {0};   // track used blocks

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

        printf("\nEnter file name: ");
        scanf("%s", f[i].fname);

        // Get a free starting block
        while (1) {
            printf("Enter starting block: ");
            scanf("%d", &f[i].start);

            if (used[f[i].start] == 1) {
                printf("Block already allocated. Enter a different block.\n");
            } else {
                used[f[i].start] = 1;   // mark as used
                break;
            }
        }

        printf("Enter number of blocks: ");
        scanf("%d", &f[i].nblocks);

        // Get block numbers and ensure they are free
        while (1) {
            int valid = 1;

            printf("Enter %d block numbers: ", f[i].nblocks);
            for (j = 0; j < f[i].nblocks; j++)
                scanf("%d", &f[i].block[j]);

            for (j = 0; j < f[i].nblocks; j++) {
                if (used[f[i].block[j]] == 1) {
                    valid = 0;
                    break;
                }
            }

            if (valid)
                break;
            else
                printf("One or more blocks already allocated. Enter again.\n");
        }

        // Mark these blocks as used
        for (j = 0; j < f[i].nblocks; j++)
            used[f[i].block[j]] = 1;
    }

    // Display all files
    printf("\nFile\tStart\tBlocks\n");
    for (i = 0; i < n; i++) {
        printf("%s\t%d\t", f[i].fname, f[i].start);
        for (j = 0; j < f[i].nblocks; j++)
            printf("%d ", f[i].block[j]);
        printf("\n");
    }

    // Search for a file by name
    char search[10];
    int found = 0;

    printf("\nEnter file name to display its details: ");
    scanf("%s", search);

    for (i = 0; i < n; i++) {
        if (strcmp(f[i].fname, search) == 0) {
            found = 1;

            printf("\nFile Name: %s", f[i].fname);
            printf("\nStarting Block: %d", f[i].start);
            printf("\nNumber of Blocks: %d", f[i].nblocks);
            printf("\nBlocks occupied: ");
            for (j = 0; j < f[i].nblocks; j++)
                printf("%4d", f[i].block[j]);
            printf("\n");
            break;
        }
    }

    if (!found)
        printf("\nFile NOT FOUND!\n");

    return 0;
}
