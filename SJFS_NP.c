#include <stdio.h>   // printf, scanf
#include <stdlib.h>  // general utilities (not strictly required here)

/*
 * Structure to store process information
 * - id: process identifier (1-based, for printing)
 * - bt: burst time (CPU time required)
 * - at: arrival time (when process becomes ready)
 * - ct: completion time (when process finishes)
 * - tat: turnaround time (ct - at)
 * - wt: waiting time (tat - bt)
 * - done: flag indicating whether the process has finished (0 = not done, 1 = done)
 */
struct Process {
    int id;     // Process ID
    int bt;     // Burst Time
    int at;     // Arrival Time
    int ct;     // Completion Time
    int tat;    // Turnaround Time
    int wt;     // Waiting Time
    int done;   // Completion flag (0/1)
};

int main() {
    int n;
    /* Read number of processes from the user. The program assumes valid integer input. */
    printf("Number of processes: ");
    scanf("%d", &n);

    /* Fixed-size array to hold process info. The code uses only the first 'n' entries. */
    struct Process procs[100];

    /* Read burst times for each process. We also initialize 'id' and 'done' here. */
    printf("Burst time: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].bt);  // read burst time for process i
        procs[i].id = i + 1;         // set human-friendly ID (1,2,...)
        procs[i].done = 0;          // mark as not yet completed
    }

    /* Read arrival times for each process. Order of input should match burst times above. */
    printf("Arrival time: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &procs[i].at);
    }

    /*
     * Scheduling simulation variables:
     * - completed: how many processes have finished
     * - time: current simulation time (CPU clock)
     * - gantt: simple array recording the execution order (process IDs)
     */
    int completed = 0, time = 0;
    int gantt[100], gsize = 0;

    /* Main loop: keep scheduling until all processes are completed. */
    while (completed < n) {
        /*
         * Choose the index 'idx' of the ready process with the smallest burst time.
         * 'min_bt' starts large so any real burst time will be smaller.
         */
        int idx = -1, min_bt = 1000000000; /* large sentinel for min search */
        for (int i = 0; i < n; i++) {
            /* Consider process i only if it's not done and it has arrived */
            if (!procs[i].done && procs[i].at <= time && procs[i].bt < min_bt) {
                min_bt = procs[i].bt;  // update smallest burst time found
                idx = i;               // remember index of chosen process
            }
        }

        /* If no process is ready at the current time, advance time by 1 (CPU idle). */
        if (idx == -1) {
            time++;
            continue;  // try again at the next time unit
        }

        /*
         * Safety check: if time is before the chosen process's arrival, jump forward.
         * (This shouldn't happen because we checked at <= time above, but it's harmless.)
         */
        if (time < procs[idx].at)
            time = procs[idx].at;

        /* Run the chosen process to completion (non-preemptive): advance time by its BT */
        time += procs[idx].bt;

        /* Record completion time and mark process done */
        procs[idx].ct = time;
        procs[idx].done = 1;

        /* Append process ID to the Gantt sequence */
        gantt[gsize++] = procs[idx].id;

        /* Increase finished count */
        completed++;
    }

    /* Compute totals for average WT and TAT */
    double totalWT = 0, totalTAT = 0;

    /* Print process table header */
    printf("\nProcess Table:\n");
    printf("PID\tBT\tAT\tCT\tTAT\tWT\n");

    /* For each process compute TAT and WT, accumulate totals, and print row */
    for (int i = 0; i < n; i++) {
        procs[i].tat = procs[i].ct - procs[i].at;    // turnaround = completion - arrival
        procs[i].wt = procs[i].tat - procs[i].bt;    // waiting = turnaround - burst
        totalWT += procs[i].wt;
        totalTAT += procs[i].tat;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               procs[i].id, procs[i].bt, procs[i].at, procs[i].ct, procs[i].tat, procs[i].wt);
    }

    /* Print a simple Gantt chart (execution order). This shows order but not timing. */
    printf("\nGantt Chart: ");
    for (int i = 0; i < gsize; i++) {
        printf("P%d ", gantt[i]);
    }
    printf("\n");

    /* Print average waiting time and average turnaround time */
    printf("Average waiting time: %.2lf\n", totalWT / n);
    printf("Average turnaround time: %.2lf\n", totalTAT / n);

    return 0;
}