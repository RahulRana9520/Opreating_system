#include <stdio.h>
#include <stdlib.h>

/*
 LRU Page Replacement
 Input:
 - number of frames available (int)
 - number of requests n (int)
 - n space-separated page numbers

 Output:
 - Total number of page faults: <value>

 Implementation notes:
 - Uses arrays to store frames and last-used timestamps.
 - When a page fault occurs and frames are full, replace the page with
   the smallest last-used time (least recently used).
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
    int *lastused = malloc(sizeof(int) * frames);
    if (!frame || !lastused) return 1;

    for (int i = 0; i < frames; i++) frame[i] = -1, lastused[i] = -1;

    int page_faults = 0;
    int time = 0; // logical clock to record usage order

    for (int i = 0; i < n; i++) {
        int p = pages[i];
        time++;
        int hit = -1;
        for (int j = 0; j < frames; j++) {
            if (frame[j] == p) { hit = j; break; }
        }
        if (hit != -1) {
            lastused[hit] = time; // update recent use
        } else {
            // page fault
            page_faults++;
            // find empty frame if any
            int empty = -1;
            for (int j = 0; j < frames; j++) if (frame[j] == -1) { empty = j; break; }
            if (empty != -1) {
                frame[empty] = p;
                lastused[empty] = time;
            } else {
                // find least recently used frame
                int lru_index = 0;
                int min_time = lastused[0];
                for (int j = 1; j < frames; j++) {
                    if (lastused[j] < min_time) {
                        min_time = lastused[j];
                        lru_index = j;
                    }
                }
                frame[lru_index] = p;
                lastused[lru_index] = time;
            }
        }
    }

    printf("Total number of page faults : %d\n", page_faults);

    free(pages);
    free(frame);
    free(lastused);
    return 0;
}
