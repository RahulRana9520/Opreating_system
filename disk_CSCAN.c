#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 C-SCAN disk scheduling
 Prompts:
 - Enter number of disk requests: <n>
 - Enter the requests (space-separated): <r1 r2 ... rn>
 - Enter initial head position: <head>
 - Enter initial direction (L for left / R for right): <L/R>

 Output:
 - Total seek movement: <value>

 Notes:
 - Tracks assumed to range 0..199. C-SCAN moves in one direction servicing requests,
   goes to the end, then jumps to the other end (the jump is NOT counted), and
   continues servicing in the same direction.
*/

int cmp_int(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n;
    printf("Enter number of disk requests: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    int *req = malloc(sizeof(int) * n);
    if (!req) return 1;
    printf("Enter the requests (space-separated): ");
    for (int i = 0; i < n; i++) scanf("%d", &req[i]);

    int head;
    printf("Enter initial head position: ");
    scanf("%d", &head);

    char dirc[8];
    printf("Enter initial direction (L for left / R for right): ");
    scanf("%s", dirc);
    char dir = (dirc[0] == 'L' || dirc[0] == 'l') ? 'L' : 'R';

    const int MAX_TRACK = 199;

    // Sort requests
    qsort(req, n, sizeof(int), cmp_int);

    // split into left (< head) and right (>= head)
    int *left = malloc(sizeof(int) * n);
    int *right = malloc(sizeof(int) * n);
    int lcnt = 0, rcnt = 0;

    for (int i = 0; i < n; i++) {
        if (req[i] < head) left[lcnt++] = req[i];
        else right[rcnt++] = req[i];
    }

    long long total = 0;
    int cur = head;

    if (dir == 'R') {
        // service right ascending
        for (int i = 0; i < rcnt; i++) {
            total += llabs((long long)right[i] - cur);
            cur = right[i];
        }
        // go to end (count movement to end)
        total += llabs((long long)MAX_TRACK - cur);
        // jump to 0 -- jump not counted
        cur = 0;
        // service left ascending from 0
        for (int i = 0; i < lcnt; i++) {
            total += llabs((long long)left[i] - cur);
            cur = left[i];
        }
    } else {
        // dir == 'L'
        // service left descending
        for (int i = lcnt - 1; i >= 0; i--) {
            total += llabs((long long)left[i] - cur);
            cur = left[i];
        }
        // go to 0
        total += llabs((long long)cur - 0);
        // jump to end (199) - not counted
        cur = MAX_TRACK;
        // service right descending (from high to low) -- service those >= head in descending order
        for (int i = rcnt - 1; i >= 0; i--) {
            total += llabs((long long)right[i] - cur);
            cur = right[i];
        }
    }

    printf("Total seek movement: %lld\n", total);

    free(req);
    free(left);
    free(right);
    return 0;
}
