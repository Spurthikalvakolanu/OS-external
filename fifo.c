#include <stdio.h>

int main() {
    int framesize, streamlength;

    printf("Enter frame size: ");
    scanf("%d", &framesize);

    printf("Enter stream length: ");
    scanf("%d", &streamlength);

    int count = 0, replace = 0, ph = 0, pf = 0;

    int arr[streamlength];
    printf("Enter input stream followed by spaces: ");
    for (int i = 0; i < streamlength; i++) {
        scanf("%d", &arr[i]);
    }

    int frames[framesize];

    for (int i = 0; i < streamlength; i++) {
        int found = 0;

        // Check if page is already in frames
        for (int j = 0; j < count; j++) {
            if (frames[j] == arr[i]) {
                ph++;        // page hit
                found = 1;
                break;
            }
        }

        // Page fault if not found
        if (!found) {
            pf++;

            if (count < framesize) {
                // Still space in frames
                frames[count++] = arr[i];
            } else {
                // FIFO replacement
                frames[replace] = arr[i];
                replace = (replace + 1) % framesize;
            }
        }

        // Print current frame status
        printf("Page - %d: ", i + 1);
        for (int j = 0; j < framesize; j++) {
            if (j < count) {
                printf("%d ", frames[j]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    printf("Total page faults = %d\n", pf);
    printf("Total page hits = %d\n", ph);
    printf("Hit ratio = %.2f\n", (float)ph / streamlength);
    printf("Miss ratio = %.2f\n", (float)pf / streamlength);

    return 0;
}
