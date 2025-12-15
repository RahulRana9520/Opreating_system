#include <stdio.h>
#include <stdlib.h>

struct Process {
    int id;
    int bt;
    int at;
    int ct;
    int tat;
    int wt;
};

int main() {
    int n;
    printf("Number of processes: ");
    scanf("%d", &n);

    struct Process procs[100];

    printf("Burst time: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].bt);
        procs[i].id = i + 1;
    }

    printf("Arrival time: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].at); 
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (procs[j].at > procs[j + 1].at) {
                struct Process temp = procs[j];
                procs[j] = procs[j + 1];
                procs[j + 1] = temp;
            }
        }
    }

    int time = 0;
    int gantt[100], gsize = 0;

    for (int i = 0; i < n; i++) {
        if (time < procs[i].at){
            time = procs[i].at;
        }
        time += procs[i].bt;
        procs[i].ct = time;
        gantt[gsize++] = procs[i].id;
    }

    double totalWT = 0, totalTAT = 0;

    printf("\nProcess Table:\n");
    printf("PID\tBT\tAT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        procs[i].tat = procs[i].ct - procs[i].at;
        procs[i].wt = procs[i].tat - procs[i].bt;
        totalWT += procs[i].wt;
        totalTAT += procs[i].tat;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", procs[i].id, procs[i].bt, procs[i].at, procs[i].ct, procs[i].tat, procs[i].wt);
    }

    printf("\nGantt Chart: ");
    for (int i = 0; i < gsize; i++) {
        printf("P%d ", gantt[i]);
    }
    printf("\n");

    printf("Average waiting time: %.2lf\n", totalWT / n);
    printf("Average turnaround time: %.2lf\n", totalTAT / n);

    return 0;
}
