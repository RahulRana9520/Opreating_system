/*
 * 04_producer_consumer.c
 * Demonstrates the producer-consumer problem using POSIX threads and semaphores.
 * Build (Unix/WSL): gcc -o 04_producer_consumer 04_producer_consumer.c -pthread
 * This program creates one producer and one consumer writing/reading integers
 * into a fixed-size circular buffer. Semaphores control empty/full and a mutex
 * protects the buffer.
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define PRODUCE_COUNT 20

int buffer[BUFFER_SIZE];
int in = 0, out = 0;

pthread_mutex_t mutex;
sem_t empty_slots, filled_slots;

void *producer(void *arg) {
    for (int i = 1; i <= PRODUCE_COUNT; i++) {
        sem_wait(&empty_slots);
        pthread_mutex_lock(&mutex);
        buffer[in] = i;
        printf("Producer produced: %d (slot %d)\n", i, in);
        in = (in + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&mutex);
        sem_post(&filled_slots);
        usleep(100000); /* slow down for demo */
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 1; i <= PRODUCE_COUNT; i++) {
        sem_wait(&filled_slots);
        pthread_mutex_lock(&mutex);
        int val = buffer[out];
        printf("Consumer consumed: %d (slot %d)\n", val, out);
        out = (out + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&mutex);
        sem_post(&empty_slots);
        usleep(150000);
    }
    return NULL;
}

int main(void) {
    pthread_t prod, cons;

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&filled_slots, 0, 0);

    if (pthread_create(&prod, NULL, producer, NULL) != 0) { perror("pthread_create"); return 1; }
    if (pthread_create(&cons, NULL, consumer, NULL) != 0) { perror("pthread_create"); return 1; }

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&filled_slots);
    pthread_mutex_destroy(&mutex);

    return 0;
}
