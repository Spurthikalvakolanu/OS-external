#include <stdio.h>

// Swap two elements in array
void swap(int *arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Bubble sort by burst time using index array
// If burst times are same, maintain original order via index
void bubbleSortBurst(int n, int *index, int *bt) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (bt[index[j]] > bt[index[j + 1]]) {
                swap(index, j, j + 1);
            }
            else if (bt[index[j]] == bt[index[j + 1]]) {
                if (index[j] > index[j + 1]) {
                    swap(index, j, j + 1);
                }
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int index[n];
    char pid[n][20];
    int at[n], bt[n], ct[n], tat[n], wt[n];
    float avg_tat = 0, avg_wt = 0;

    // Initialize index and arrival times = 0
    for (int i = 0; i < n; i++) {
        index[i] = i;
        at[i] = 0;   // All arrival times are 0
    }

    for (int i = 0; i < n; i++) {
        printf("Enter process id for process %d: ", i + 1);
        scanf("%19s", pid[i]);
    }

    for (int i = 0; i < n; i++) {
        printf("Enter burst time for %s: ", pid[i]);
        scanf("%d", &bt[i]);
    }

    // Sort only by burst time (SJF Non-Preemptive)
    bubbleSortBurst(n, index, bt);

    // SJF Scheduling Calculations
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        ct[index[i]] = current_time + bt[index[i]];
        current_time = ct[index[i]];
    }

    // TAT & WT Calculation (AT = 0 for all)
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];      // effectively tat[i] = ct[i]
        wt[i] = tat[i] - bt[i];
        avg_tat += tat[i];
        avg_wt += wt[i];
    }

    avg_tat /= n;
    avg_wt /= n;

    // Output
    printf("\nProcess   Arrival  Burst  Completion  TurnAround  Waiting\n");
    for (int i = 0; i < n; i++) {
        printf("%-9s%-9d%-7d%-12d%-12d%-9d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);
    printf("Average Waiting Time    = %.2f\n", avg_wt);

    return 0;
}
