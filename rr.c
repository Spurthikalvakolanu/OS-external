#include<stdio.h>

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter time quantum: ");
    scanf("%d", &tq);

    int pid[n], at[n], bt[n];
    int ct[n], tat[n], wt[n], rem_bt[n], completed[n];
    int t = 0, count = 0;
    float total_tat = 0.0, total_wt = 0.0;

    for (int i = 0; i < n; i++) {
        printf("Enter PID AT BT: P");
        scanf("%d %d %d", &pid[i], &at[i], &bt[i]);
        rem_bt[i] = bt[i];     // remaining burst time
        completed[i] = 0;      // not completed
    }

    while (count < n) {
        int any_ready = 0;

        for (int i = 0; i < n; i++) {
            // process is not finished and has arrived
            if (!completed[i] && at[i] <= t && rem_bt[i] > 0) {
                any_ready = 1;

                if (rem_bt[i] > tq) {
                    // run for one full time quantum
                    t += tq;
                    rem_bt[i] -= tq;
                } else {
                    // finish this process in this turn
                    t += rem_bt[i];
                    rem_bt[i] = 0;
                    completed[i] = 1;
                    count++;

                    ct[i] = t;
                    tat[i] = ct[i] - at[i];
                    wt[i]  = tat[i] - bt[i];

                    total_tat += tat[i];
                    total_wt  += wt[i];
                }
            }
        }

        // If no process is ready at current time, jump to next arrival time
        if (!any_ready) {
            int min_at = -1;
            for (int i = 0; i < n; i++) {
                if (!completed[i]) {
                    if (min_at == -1 || at[i] < min_at) {
                        min_at = at[i];
                    }
                }
            }
            if (min_at > t) {
                t = min_at;
            }
        }
    }

    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("Average TAT: %.2f ms\n", total_tat / n);
    printf("Average WT: %.2f ms\n", total_wt / n);

    return 0;
}
