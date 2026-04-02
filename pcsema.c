#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define MAX_ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0, out = 0, current_count = 0;

sem_t empty_slots;
sem_t full_slots;
sem_t mutex;

void *producer(void *arg) {
    int item = 0, produced_count = 0;

    while (produced_count < MAX_ITEMS) {
        item++;

        sem_wait(&empty_slots);
        sem_wait(&mutex);

        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        current_count++;

        printf("Producer produced: %d\n", item);

        sem_post(&mutex);
        sem_post(&full_slots);

        produced_count++;
        sleep(1);
    }

    printf("Producer has finished producing.\n");
    return NULL;
}

void *consumer(void *arg) {
    int item, consumed_count = 0;

    while (consumed_count < MAX_ITEMS) {

        // Non-blocking check for full_slots
        if (sem_trywait(&full_slots) != 0) {
            printf("Buffer empty… consumer cannot consume now.\n");
            sleep(1);
            continue;
        }

        sem_wait(&mutex);

        item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        current_count--;

        printf("Consumer consumed: %d\n", item);

        sem_post(&mutex);
        sem_post(&empty_slots);

        consumed_count++;
        sleep(1);
    }

    printf("Consumer has finished consuming.\n");
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    sem_init(&mutex, 0, 1);

    // Start consumer first
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_create(&producer_thread, NULL, producer, NULL);

    pthread_join(consumer_thread, NULL);
    pthread_join(producer_thread, NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    sem_destroy(&mutex);

    return 0;
}