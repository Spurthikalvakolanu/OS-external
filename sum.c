#include <stdio.h>
#include <pthread.h>

int n, sum = 0;          // Global variables: input number and result

void* calcSum(void* arg) {
    for(int i = 1; i <= n; i++) {  // Loop from 1 to n
        sum += i;                 // Add each number to sum
    }
    return NULL;                  // End thread
}

int main() {
    pthread_t t;                 // A single thread

    printf("Enter value of n: "); // Ask user input
    scanf("%d", &n);              // Read n from keyboard

    pthread_create(&t, NULL, calcSum, NULL); // Start thread
    pthread_join(t, NULL);       // Wait for thread to finish

    printf("Sum = %d\n", sum);   // Print result
    return 0;
}
