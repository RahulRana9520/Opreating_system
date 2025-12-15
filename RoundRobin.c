#include <stdio.h>
#include <stdlib.h>

struct Process {
    int id;
    int bt;
    int at;
    int rt; // Remaining Time
    int ct;
    int tat;
    int wt;
    int done;
};

int main() {
    int n, tq;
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

    printf("Time quantum: ");
    scanf("%d", &tq);

    int completed = 0, time = 0;
    int gantt[1000], gsize = 0;
    int ready[100], front = 0, rear = 0;
    int visited[100] = {0};

    while (completed < n) {
        // Add newly arrived processes to ready queue
        for (int i = 0; i < n; i++) {
            if (!visited[i] && procs[i].at <= time && procs[i].rt > 0) {
                ready[rear++] = i;
                visited[i] = 1;
            }
        }

        if (front == rear) { // No process in ready queue
            gantt[gsize++] = -1; // CPU idle
            time++;
            continue;
        }

        int idx = ready[front++];
        int exec_time = (procs[idx].rt < tq) ? procs[idx].rt : tq;
        for (int t = 0; t < exec_time; t++) {
            gantt[gsize++] = procs[idx].id;
        }
        time += exec_time;
        procs[idx].rt -= exec_time;

        // Add newly arrived processes during execution
        for (int i = 0; i < n; i++) {
            if (!visited[i] && procs[i].at <= time && procs[i].rt > 0) {
                ready[rear++] = i;
                visited[i] = 1;
            }
        }

        if (procs[idx].rt == 0 && !procs[idx].done) {
            procs[idx].ct = time;
            procs[idx].done = 1;
            completed++;
        } else if (procs[idx].rt > 0) {
            ready[rear++] = idx; // Re-add to queue
        }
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