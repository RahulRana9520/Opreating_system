/*
 * 01_parent_pipe.c
 * Demonstrates parent-child communication using an anonymous pipe.
 * Child writes a message; parent reads and prints it.
 * Build (Unix/WSL): gcc -o 01_parent_pipe 01_parent_pipe.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>

int main(void) {
    int fd[2];
    pid_t pid;
    char writebuf[] = "Hello from child via pipe!";
    char readbuf[256];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* Child: close read end, write message, exit */
        close(fd[0]);
        write(fd[1], writebuf, strlen(writebuf) + 1);
        close(fd[1]);
        return 0;
    } else {
        /* Parent: close write end, read and print */
        close(fd[1]);
        ssize_t n = read(fd[0], readbuf, sizeof(readbuf));
        if (n > 0) {
            printf("Parent received: %s\n", readbuf);
        } else {
            perror("read");
        }
        close(fd[0]);
    }
    return 0;
}
