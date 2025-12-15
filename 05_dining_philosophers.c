/*
 * 05_dining_philosophers.c
 * Classic dining philosophers implemented with pthreads and mutexes.
 * Build: gcc -o 05_dining_philosophers 05_dining_philosophers.c -pthread
 * This version uses an ordering rule (odd/even) to avoid deadlock.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5
#define ROUNDS 3

pthread_mutex_t forks[N];

void *philosopher(void *arg) {
    int id = (int)(long)arg;
    for (int r = 0; r < ROUNDS; r++) {
        printf("Philosopher %d is thinking\n", id);
        usleep(100000 + (rand() % 200000));

        int left = id;
        int right = (id + 1) % N;

        /* impose order: even philosophers pick left then right, odd pick right then left */
        if (id % 2 == 0) {
            pthread_mutex_lock(&forks[left]);
            pthread_mutex_lock(&forks[right]);
        } else {
            pthread_mutex_lock(&forks[right]);
            pthread_mutex_lock(&forks[left]);
        }

        printf("Philosopher %d is eating (round %d)\n", id, r+1);
        usleep(150000 + (rand() % 200000));

        pthread_mutex_unlock(&forks[left]);
        pthread_mutex_unlock(&forks[right]);
    }
    return NULL;
}

int main(void) {
    pthread_t th[N];
    srand((unsigned)time(NULL));

    for (int i = 0; i < N; i++) pthread_mutex_init(&forks[i], NULL);

    for (int i = 0; i < N; i++) pthread_create(&th[i], NULL, philosopher, (void*)(long)i);

    for (int i = 0; i < N; i++) pthread_join(th[i], NULL);

    for (int i = 0; i < N; i++) pthread_mutex_destroy(&forks[i]);

    return 0;
}
