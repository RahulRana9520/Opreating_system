#include <stdio.h>
#include <stdlib.h>

/*
 FIFO Page Replacement
 Input:
 - number of frames available (int)
 - number of requests n (int)
 - n space-separated page numbers

 Output:
 - Total number of page faults: <value>
*/

int main() {
    int frames;
    if (scanf("%d", &frames) != 1) return 0;

    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *pages = malloc(sizeof(int) * n);
    if (!pages) return 1;
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);

    if (frames <= 0) {
        printf("Total number of page faults : %d\n", n);
        free(pages);
        return 0;
    }

    int *frame = malloc(sizeof(int) * frames);
    int *present = malloc(sizeof(int) * 10000); // small bitmap for quick check (pages assumed <10000)
    if (!frame || !present) return 1;

    for (int i = 0; i < frames; i++) frame[i] = -1;
    for (int i = 0; i < 10000; i++) present[i] = 0;

    int next_to_replace = 0; // FIFO pointer
    int page_faults = 0;
    int filled = 0;

    for (int i = 0; i < n; i++) {
        int p = pages[i];
        if (p >= 0 && p < 10000 && present[p]) {
            // hit: do nothing
        } else {
            // page fault
            page_faults++;
            if (filled < frames) {
                frame[filled] = p;
                if (p >= 0 && p < 10000) present[p] = 1;
                filled++;
            } else {
                // replace FIFO
                int old = frame[next_to_replace];
                if (old >=0 && old < 10000) present[old] = 0;
                frame[next_to_replace] = p;
                if (p >=0 && p < 10000) present[p] = 1;
                next_to_replace = (next_to_replace + 1) % frames;
            }
        }
    }

    printf("Total number of page faults : %d\n", page_faults);

    free(pages);
    free(frame);
    free(present);
    return 0;
}
