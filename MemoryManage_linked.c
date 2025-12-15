#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 Linked file allocation
 Input sequence (prompts shown):
 - Enter number of files : <F>
 For each file i (1..F):
 - Enter file i name : <name>
 - Enter starting block of file i : <start>    (for linked this is the first block)
 - Enter no of blocks in file i : <count>
 - Enter blocks for file i : <count space-separated block numbers>
 At the end:
 - Enter the file name to be searched : <search>

 Output: details of the searched file (if found):
 File Name    Start block   No. of blocks   Blocks occupied
 <name>       <start>       <count>         <list of blocks (the linked list)>
*/

#define MAX_FILES 100
#define MAX_NAME 64
#define MAX_BLOCKS_PER_FILE 1000

int main() {
    int F;
    printf("Enter number of files : ");
    if (scanf("%d", &F) != 1) return 0;
    if (F <= 0 || F > MAX_FILES) return 0;

    char names[MAX_FILES][MAX_NAME];
    int start[MAX_FILES];
    int count[MAX_FILES];
    int blocks[MAX_FILES][MAX_BLOCKS_PER_FILE];

    for (int i = 0; i < F; i++) {
        printf("Enter file %d name : ", i + 1);
        scanf("%s", names[i]);
        printf("Enter starting block of file %d : ", i + 1);
        scanf("%d", &start[i]);
        printf("Enter no of blocks in file %d : ", i + 1);
        scanf("%d", &count[i]);
        printf("Enter blocks for file %d : ", i + 1);
        for (int j = 0; j < count[i]; j++) scanf("%d", &blocks[i][j]);
    }

    char query[MAX_NAME];
    printf("Enter the file name to be searched : ");
    scanf("%s", query);

    int idx = -1;
    for (int i = 0; i < F; i++) {
        if (strcmp(names[i], query) == 0) { idx = i; break; }
    }

    if (idx == -1) {
        printf("File not found\n");
        return 0;
    }

    printf("\nFile Name\tStart block\tNo. of blocks\tBlocks occupied\n");
    printf("%s\t", names[idx]);
    printf("%d\t\t", start[idx]);
    printf("%d\t\t", count[idx]);

    for (int j = 0; j < count[idx]; j++) {
        if (j > 0) printf(", ");
        printf("%d", blocks[idx][j]);
    }
    printf("\n");

    return 0;
}
