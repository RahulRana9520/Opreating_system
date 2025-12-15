#include <stdio.h>
#include <stdlib.h>

struct Process {
    int id;
    int bt;
    int at;
    int prio;
    int rt; // Remaining Time
    int ct;
    int tat;
    int wt;
    int done;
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
        procs[i].done = 0;
        procs[i].rt = procs[i].bt;
    }

    printf("Arrival time: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].at);
    }

    printf("Priority (lower number = higher priority): ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].prio);
    }

    int completed = 0, time = 0;
    int gantt[1000], gsize = 0;

    while (completed < n) {
        int idx = -1, min_prio = 1e9;
        for (int i = 0; i < n; i++) {
            if (!procs[i].done && procs[i].at <= time && procs[i].rt > 0 && procs[i].prio < min_prio) {
                min_prio = procs[i].prio;
                idx = i;
            }
        }
        if (idx == -1) {
            gantt[gsize++] = -1; // CPU idle
            time++;
            continue;
        }
        gantt[gsize++] = procs[idx].id;
        procs[idx].rt--;
        time++;
        if (procs[idx].rt == 0) {
            procs[idx].ct = time;
            procs[idx].done = 1;
            completed++;
        }
    }

    double totalWT = 0, totalTAT = 0;

    printf("\nProcess Table:\n");
    printf("PID\tBT\tAT\tPRIO\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        procs[i].tat = procs[i].ct - procs[i].at;
        procs[i].wt = procs[i].tat - procs[i].bt;
        totalWT += procs[i].wt;
        totalTAT += procs[i].tat;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n", procs[i].id, procs[i].bt, procs[i].at, procs[i].prio, procs[i].ct, procs[i].tat, procs[i].wt);
    }

    printf("\nGantt Chart: ");
    for (int i = 0; i < gsize; i++) {
        if (gantt[i] == -1)
            printf("Idle ");
        else
            printf("P%d ", gantt[i]);
    }
    printf("\n");

    printf("Average waiting time: %.2lf\n", totalWT / n);
    printf("Average turnaround time: %.2lf\n", totalTAT / n);

    return 0;
}