#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0, min, index;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], ct[n], tat[n], wt[n], p[n], done[n];

    for(i = 0; i < n; i++) {
        printf("Enter AT and BT for P%d: ", i+1);
        scanf("%d %d", &at[i], &bt[i]);
        p[i] = i + 1;
        done[i] = 0;
    }

    while(completed < n) {
        min = 9999;
        index = -1;

        for(i = 0; i < n; i++) {
            if(at[i] <= time && done[i] == 0) {
                if(bt[i] < min) {
                    min = bt[i];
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

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i], at[i], bt[i], ct[i], tat[i], wt[i]);
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nAverage WT = %.2f", avg_wt / n);
    printf("\nAverage TAT = %.2f\n", avg_tat / n);

    return 0;
}