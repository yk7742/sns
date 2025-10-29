#include <stdio.h>

int main() {
    int i, n, bt[20], bt_cp[20], tat[20], wt[20];
    int qt, time = 0, done = 0, gt[50], me[50], l = 0, k = 1;
    float wt_avg = 0, tat_avg = 0;

    printf("\nEnter the number of Processes (Max 20): ");
    scanf("%d", &n);

    printf("\nEnter the Burst Time of Each Process:\n");
    for (i = 0; i < n; i++) {
        printf("P%d : ", i + 1);
        scanf("%d", &bt[i]);
        bt_cp[i] = bt[i];
    }

    printf("\nEnter the Time Quantum: ");
    scanf("%d", &qt);

    me[0] = 0; 

    while (1) {
        done = 1;
        for (i = 0; i < n; i++) {
            if (bt_cp[i] > 0) {
                done = 0;
                if (bt_cp[i] > qt) {
                    time += qt;
                    bt_cp[i] -= qt;
                    gt[l++] = i + 1;
                    me[k++] = time;
                } else {
                    time += bt_cp[i];
                    tat[i] = time; 
                    bt_cp[i] = 0;
                    gt[l++] = i + 1;
                    me[k++] = time;
                }
            }
        }
        if (done == 1)
            break;
    }

    
    for (i = 0; i < n; i++) {
        wt[i] = tat[i] - bt[i];
        wt_avg += wt[i];
        tat_avg += tat[i];
    }

    wt_avg /= n;
    tat_avg /= n;

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time: %.2f ms", wt_avg);
    printf("\nAverage Turnaround Time: %.2f ms\n", tat_avg);

    
    printf("\n\n\t\t\tGantt Chart\n\n");
    printf("-----------------------------------------------------------\n");
    for (i = 0; i < l; i++)
        printf("|   P%d   ", gt[i]);
    printf("|\n-----------------------------------------------------------\n");
    for (i = 0; i < k; i++)
        printf("%d\t", me[i]);
    printf("\n-----------------------------------------------------------\n");

    return 0;
}
