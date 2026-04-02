#include <stdio.h>

int main() {
    int framesize, streamlength;
    printf("Enter frame size: ");
    scanf("%d", &framesize);
    printf("Enter input stream length: ");
    scanf("%d", &streamlength);

    int arr[streamlength];
    printf("Enter the input stream separated by spaces: ");
    for (int i = 0; i < streamlength; i++) {
        scanf("%d", &arr[i]);
    }

    int frames[framesize];
    int count = 0, pf = 0, ph = 0;

    for (int i = 0; i < streamlength; i++) {
        int found = 0;

        // Check if page already in frames (HIT)
        for (int j = 0; j < count; j++) {
            if (frames[j] == arr[i]) {
                found = 1;
                ph++;
                break;
            }
        }

        // If page not found (FAULT)
        if (!found) {
            pf++;

            // If frames are not full
            if (count < framesize) {
                frames[count++] = arr[i];
            } else {
                // Optimal replacement logic
                int farthest = -1, indexToReplace = -1;

                for (int j = 0; j < framesize; j++) {
                    int nextUse = -1;

                    // Look ahead to find next use of this frame page
                    for (int k = i + 1; k < streamlength; k++) {
                        if (frames[j] == arr[k]) {
                            nextUse = k;
                            break;
                        }
                    }

                    // If page not used again, replace immediately
                    if (nextUse == -1) {
                        indexToReplace = j;
                        break;
                    }

                    // Otherwise, track the page used farthest in future
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        indexToReplace = j;
                    }
                }

                // Replace that page
                fraames[indexToReplace] = arr[i];
            }
        }

        // Print frame contents
        printf("Page-%d: ", i + 1);
        for (int j = 0; j < framesize; j++) {
            if (j < count)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("\nPage Faults = %d\n", pf);
    printf("Page Hits = %d\n", ph);
    printf("Hit Ratio = %.2f\n", (float)ph / streamlength);
    printf("Miss Ratio = %.2f\n", (float)pf / streamlength);

    return 0;
}
