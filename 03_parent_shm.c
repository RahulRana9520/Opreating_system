/*
 * 03_parent_shm.c
 * Demonstrates parent-child communication using SysV shared memory.
 * Child writes a message into shared memory and sets a flag; parent polls the flag
 * and reads the message. This example uses a simple busy-wait flag for clarity.
 * Build (Unix/WSL): gcc -o 03_parent_shm 03_parent_shm.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define SHM_SIZE 512

struct shm_region {
    int ready; /* 0 = not ready, 1 = ready */
    char msg[SHM_SIZE - sizeof(int)];
};

int main(void) {
    key_t key = ftok(".", 'S');
    if (key == -1) { perror("ftok"); return 1; }

    int shmid = shmget(key, sizeof(struct shm_region), IPC_CREAT | 0600);
    if (shmid == -1) { perror("shmget"); return 1; }

    struct shm_region *shm = shmat(shmid, NULL, 0);
    if (shm == (void*)-1) { perror("shmat"); return 1; }

    shm->ready = 0; /* initialize flag */

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        /* Child: write a message and set flag */
        const char *text = "Hello from child via shared memory!";
        strncpy(shm->msg, text, sizeof(shm->msg)-1);
        shm->msg[sizeof(shm->msg)-1] = '\0';
        /* small sleep to simulate work */
        sleep(1);
        shm->ready = 1;
        return 0;
    } else {
        /* Parent: wait for ready flag then read message */
        while (shm->ready == 0) {
            usleep(10000); /* 10ms sleep to avoid busy burning CPU */
        }
        printf("Parent read: %s\n", shm->msg);

        /* detach and remove shared memory segment */
        shmdt(shm);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}
