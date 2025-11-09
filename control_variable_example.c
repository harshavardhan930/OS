#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
int buffer = 0;

pthread_mutex_t lock;
pthread_cond_t not_full;
pthread_cond_t not_empty;

void* producer(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        while (buffer == BUFFER_SIZE) {
            // Wait until buffer has space
            pthread_cond_wait(&not_full, &lock);
        }
        buffer++;
        printf("Produced, buffer = %d\n", buffer);
        pthread_cond_signal(&not_empty);  // Wake up consumer
        pthread_mutex_unlock(&lock);
        sleep(1);
    }
}

void* consumer(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        while (buffer == 0) {
            // Wait until buffer has data
            pthread_cond_wait(&not_empty, &lock);
        }
        buffer--;
        printf("Consumed, buffer = %d\n", buffer);
        pthread_cond_signal(&not_full);  // Wake up producer
        pthread_mutex_unlock(&lock);
        sleep(2);
    }
}

int main() {
    pthread_t prod, cons;

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
}

