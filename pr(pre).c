#include<stdio.h>
#include<limits.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], at[n], bt[n], pri[n];
    int ct[n], tat[n], wt[n], completed[n], rem_bt[n];
    int t = 0, count = 0;
    float total_tat = 0.0, total_wt = 0.0;

    for (int i = 0; i < n; i++) {
        printf("Enter PID AT BT PRI: P");
        scanf("%d %d %d %d", &pid[i], &at[i], &bt[i], &pri[i]);
        completed[i] = 0;      // not completed
        rem_bt[i] = bt[i];     // remaining burst time
    }

    while (count < n) {
        int idx = -1;
        int min_pri = INT_MAX;

        // Find process with highest priority (smallest pri value)
        // that has arrived (at <= t), not completed, and rem_bt > 0
        for (int i = 0; i < n; i++) {
            if (at[i] <= t && !completed[i] && rem_bt[i] > 0) {
                if (pri[i] < min_pri) {
                    min_pri = pri[i];
                    idx = i;
                }
                // Optional tie-breaker: if same priority, earlier arrival
                else if (pri[i] == min_pri) {
                    if (at[i] < at[idx]) {
                        idx = i;
                    }
                }
            }
        }

        // If no process is ready at time t
        if (idx == -1) {
            int min_at = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!completed[i] && at[i] < min_at) {
                    min_at = at[i];
                }
            }
            t = min_at;   // jump time to next arrival
            continue;
        }

        // Execute the selected process for 1 unit (PREEMPTIVE)
        rem_bt[idx]--;
        t++;   // time moves by 1 unit

        // If this process just finished now
        if (rem_bt[idx] == 0) {
            completed[idx] = 1;
            count++;
            ct[idx] = t;                // completion time
            tat[idx] = ct[idx] - at[idx];
            wt[idx]  = tat[idx] - bt[idx];

            total_tat += tat[idx];
            total_wt  += wt[idx];
        }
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
