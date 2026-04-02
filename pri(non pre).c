#include<stdio.h>
#include<limits.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);   // removed \n

    int pid[n], at[n], bt[n], pri[n], ct[n], tat[n], wt[n], completed[n];
    int t = 0, count = 0;
    float total_tat = 0.0, total_wt = 0.0;

    for (int i = 0; i < n; i++) {
        printf("Enter PID AT BT PRI: P");
        scanf("%d %d %d %d", &pid[i], &at[i], &bt[i], &pri[i]); // removed \n
        completed[i] = 0;   // initially, not completed
    }

    while (count < n) {
        int idx = -1;
        int min_pri = INT_MAX;

        // Find process with highest priority (smallest pri value)
        // that has already arrived (at <= t) and not completed
        for (int i = 0; i < n; i++) {
            if (at[i] <= t && !completed[i] && pri[i] < min_pri) {
                min_pri = pri[i];
                idx = i;
            }
        }

        // If no process has arrived yet at time t
        if (idx == -1) {
            int min_at = INT_MAX;
            // Find earliest arrival time among remaining processes
            for (int i = 0; i < n; i++) {
                if (!completed[i] && at[i] < min_at) {
                    min_at = at[i];
                }
            }
            t = min_at;  // jump time to next arrival
            continue;
        }

        // Execute the selected process completely (non-preemptive)
        t = t + bt[idx];
        ct[idx] = t;
        completed[idx] = 1;
        count++;

        tat[idx] = ct[idx] - at[idx];
        wt[idx] = tat[idx] - bt[idx];

        total_tat += tat[idx];
        total_wt  += wt[idx];   // fixed += here
    }

    printf("PID\tAT\tBT\tPRI\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], pri[i], ct[i], tat[i], wt[i]);
    }

    printf("Average TAT: %.2f ms\n", total_tat / n);
    printf("Average WT: %.2f ms\n", total_wt / n);

    return 0;
}
