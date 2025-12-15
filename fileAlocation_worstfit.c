#include <stdio.h>
#include <stdlib.h>

/*
 Worst Fit memory allocation
 Input format (prompts shown):
 - Enter number of free blocks available : <b>
 - <b space-separated block sizes>
 - Enter number of processes : <p>
 - <p space-separated process sizes>

 Output (p lines):
 For each process prints: "<process_size> - <block_index>" (1-based)
 or "<process_size> - no free block allocated"
*/

int main() {
    int b;
    printf("Enter number of free blocks available : ");
    if (scanf("%d", &b) != 1) return 0;

    int blocks[b];
    for (int i = 0; i < b; i++) scanf("%d", &blocks[i]);

    int p;
    printf("Enter number of processes : ");
    scanf("%d", &p);

    int procs[p];
    for (int i = 0; i < p; i++) scanf("%d", &procs[i]);

    int assigned[p];
    for (int i = 0; i < p; i++) assigned[i] = -1;

    /* For each process, choose the largest block that fits (worst fit) */
    for (int i = 0; i < p; i++) {
        int worst = -1;
        for (int j = 0; j < b; j++) {
            if (blocks[j] >= procs[i]) {
                if (worst == -1 || blocks[j] > blocks[worst]) {
                    worst = j;
                }
            }
        }
        if (worst != -1) {
            assigned[i] = worst;
            blocks[worst] = -1; // mark used
        }
    }

    for (int i = 0; i < p; i++) {
        if (assigned[i] != -1)
            printf("%d - %d\n", procs[i], assigned[i] + 1);
        else
            printf("%d - no free block allocated\n", procs[i]);
    }

    return 0;
}
