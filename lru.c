#include <stdio.h>

int main() {
    int framesize, streamlength;

    // Take frame size input
    printf("Enter frame size: ");
    scanf("%d", &framesize);

    // Take number of page references
    printf("Enter input stream length: ");
    scanf("%d", &streamlength);

    // Array to store the page reference string
    int arr[streamlength];
    printf("Enter the input stream separated by spaces: ");
    for (int i = 0; i < streamlength; i++) {
        scanf("%d", &arr[i]);
    }

    // frames[] : stores pages currently in memory
    // recent[] : stores last used time (index) for each frame
    int frames[framesize];
    int recent[framesize];

    int count = 0; // how many frames are currently filled
    int pf = 0;    // page faults
    int ph = 0;    // page hits

    // Process each page in the reference string
    for (int i = 0; i < streamlength; i++) {
        int found = 0; // flag to check hit or miss

        // Check if current page is already in frames (HIT case)
        for (int j = 0; j < count; j++) {
            if (frames[j] == arr[i]) {
                found = 1;   // page found
                ph++;        // increase hit count
                recent[j] = i; // update last used time to current index
                break;
            }
        }

        // If page not found → Page Fault
        if (!found) {
            pf++; // increase fault count

            // If some frames are still empty, just fill them
            if (count < framesize) {
                frames[count] = arr[i]; // put page in next free frame
                recent[count] = i;      // mark last used time
                count++;                // one more frame filled
            } else {
                // All frames are full → apply LRU

                // Find index of Least Recently Used frame
                int lruIndex = 0;
                for (int k = 1; k < framesize; k++) {
                    if (recent[k] < recent[lruIndex]) {
                        lruIndex = k;
                    }
                }

                // Replace LRU page with new page
                frames[lruIndex] = arr[i];
                recent[lruIndex] = i; // update last used time
            }
        }

        // Print frame contents after this page request
        printf("Page-%d: ", i + 1);
        for (int j = 0; j < framesize; j++) {
            if (j < count)
                printf("%d ", frames[j]);
            else
                printf("- "); // empty frame
        }
        printf("\n");
    }

    // Final statistics
    printf("\nPage Faults = %d\n", pf);
    printf("Page Hits = %d\n", ph);
    printf("Hit Ratio = %.2f\n", (float)ph / streamlength);
    printf("Miss Ratio = %.2f\n", (float)pf / streamlength);

    return 0;
}
