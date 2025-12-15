/*
 * 02_parent_msgq.c
 * Demonstrates parent-child communication using a SysV message queue.
 * Child sends a message; parent receives and prints it.
 * Note: SysV IPC typically available under Unix/WSL. Build with:
 * gcc -o 02_parent_msgq 02_parent_msgq.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MSGSZ 128

struct msgbuf {
    long mtype;
    char mtext[MSGSZ];
};

int main(void) {
    key_t key = ftok(".", 'Q');
    if (key == -1) {
        perror("ftok");
        return 1;
    }

    int msqid = msgget(key, IPC_CREAT | 0600);
    if (msqid == -1) {
        perror("msgget");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        /* child: send message then exit */
        struct msgbuf sbuf;
        sbuf.mtype = 1;
        strncpy(sbuf.mtext, "Hello from child via SysV msg queue!", MSGSZ-1);
        sbuf.mtext[MSGSZ-1] = '\0';
        if (msgsnd(msqid, &sbuf, strlen(sbuf.mtext)+1, 0) == -1) {
            perror("msgsnd");
            return 1;
        }
        return 0;
    } else {
        /* parent: receive message and print */
        struct msgbuf rbuf;
        if (msgrcv(msqid, &rbuf, MSGSZ, 0, 0) == -1) {
            perror("msgrcv");
            return 1;
        }
        printf("Parent received: %s\n", rbuf.mtext);

        /* cleanup message queue */
        if (msgctl(msqid, IPC_RMID, NULL) == -1) perror("msgctl");
    }
    return 0;
}
