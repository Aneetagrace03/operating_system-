#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0, index, high;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], pr[n], ct[n], tat[n], wt[n], p[n], done[n];

    for(i = 0; i < n; i++) {
        printf("Enter AT, BT and Priority for P%d: ", i+1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
        p[i] = i + 1;
        done[i] = 0;
    }

    while(completed < n) {
        high = 9999;
        index = -1;

        for(i = 0; i < n; i++) {
            if(at[i] <= time && done[i] == 0) {
                if(pr[i] < high) {
                    high = pr[i];
                    index = i;
                }
            }
        }

        if(index == -1) {
            time++;
        } else {
            ct[index] = time + bt[index];
            time = ct[index];

            tat[index] = ct[index] - at[index];
            wt[index] = tat[index] - bt[index];

            done[index] = 1;
            completed++;
        }
    }

    float avg_wt = 0, avg_tat = 0;

    printf("\nP\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i], at[i], bt[i], pr[i], ct[i], tat[i], wt[i]);
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    // Simple Gantt Chart (based on CT order)
    printf("\nGantt Chart:\n|");
    for(i = 0; i < n; i++) {
        printf(" P%d |", p[i]);
    }

    printf("\n%d", at[0]);
    for(i = 0; i < n; i++) {
        printf("   %d", ct[i]);
    }

    printf("\n\nAverage WT = %.2f", avg_wt / n);
    printf("\nAverage TAT = %.2f\n", avg_tat / n);

    return 0;
}