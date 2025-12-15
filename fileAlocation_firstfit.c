#include <stdio.h>
#include <stdlib.h>

/*
 First Fit memory allocation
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

    /* Use dynamic allocation instead of variable-length arrays to be compatible
       with compilers that do not support VLAs (for example MSVC). */
    int *blocks = malloc(sizeof(int) * b);
    if (!blocks) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }
    for (int i = 0; i < b; i++) scanf("%d", &blocks[i]);

    int p;
    printf("Enter number of processes : ");
    scanf("%d", &p);

    int *procs = malloc(sizeof(int) * p);
    if (!procs) {
        fprintf(stderr, "Allocation failed\n");
        free(blocks);
        return 1;
    }
    for (int i = 0; i < p; i++) scanf("%d", &procs[i]);

    int *assigned = malloc(sizeof(int) * p);
    if (!assigned) {
        fprintf(stderr, "Allocation failed\n");
        free(blocks);
        free(procs);
        return 1;
    }
    for (int i = 0; i < p; i++) assigned[i] = -1;

    /* For each process, choose the first block that fits */
    for (int i = 0; i < p; i++) {
        int found = -1;
        for (int j = 0; j < b; j++) {
            if (blocks[j] >= procs[i]) {
                found = j;
                break;
            }
        }
        if (found != -1) {
            assigned[i] = found;
            blocks[found] = -1; // mark used
        }
    }

    for (int i = 0; i < p; i++) {
        if (assigned[i] != -1)
            printf("%d - %d\n", procs[i], assigned[i] + 1);
        else
            printf("%d - no free block allocated\n", procs[i]);
    }

    /* Clean up heap allocations */
    free(blocks);
    free(procs);
    free(assigned);

    return 0;
}
