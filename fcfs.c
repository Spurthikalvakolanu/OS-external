#include <stdio.h>
#include <stdlib.h>

// Swap two elements in array
void swap(int *arr, int i, int j) {
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Bubble sort by arrival time using index array
// If arrival times are same, sort by original index order
void bubbleSortArrival(int n, int *index, int *at) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (at[index[j]] > at[index[j + 1]]) {
                swap(index, j, j + 1);
            }
            else if (at[index[j]] == at[index[j + 1]]) {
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

    for (int i = 0; i < n; i++)
        index[i] = i;

    for (int i = 0; i < n; i++) {
        printf("Enter process id for process %d: ", i + 1);
        scanf("%19s", pid[i]);
    }

    for (int i = 0; i < n; i++) {
        printf("Enter arrival time for %s: ", pid[i]);
        scanf("%d", &at[i]);
        if (at[i] < 0) at[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter burst time for %s: ", pid[i]);
        scanf("%d", &bt[i]);
    }

    // Sort by arrival time and original order if tied
    bubbleSortArrival(n, index, at);

    // FCFS Scheduling Calculations
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        if (current_time < at[index[i]]) {
            current_time = at[index[i]];
        }
        ct[index[i]] = current_time + bt[index[i]];
        current_time = ct[index[i]];
    }

    // TAT & WT Calculation
    for (int i = 0; i < n; i++) {
        tat[index[i]] = ct[index[i]] - at[index[i]];
        wt[index[i]] = tat[index[i]] - bt[index[i]];
        avg_tat += tat[index[i]];
        avg_wt += wt[index[i]];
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
