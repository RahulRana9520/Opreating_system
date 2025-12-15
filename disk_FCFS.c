#include <stdio.h>
#include <stdlib.h>

/*
 Disk FCFS scheduling
 Prompts:
 - Enter number of disk requests: <n>
 - Enter the requests (space-separated): <r1 r2 ... rn>
 - Enter initial head position: <head>

 Output:
 - Total seek movement: <value>

 This is a simple FCFS for disk requests (tracks numbered 0..199 by convention).
*/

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

    long long total = 0;
    int cur = head;
    for (int i = 0; i < n; i++) {
        total += llabs((long long)req[i] - cur);
        cur = req[i];
    }

    printf("Total seek movement: %lld\n", total);

    free(req);
    return 0;
}
