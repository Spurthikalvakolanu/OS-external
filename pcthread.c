#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define MAX_ITEMS 10

int buffer[BUFFER_SIZE];
int in = 0, out = 0, current_count = 0;

pthread_mutex_t mutex;
pthread_cond_t not_full;
pthread_cond_t not_empty;

void *producer(void *arg) {
    int item = 0, produced_count = 0;

    while (produced_count < MAX_ITEMS) {
        item++;

        pthread_mutex_lock(&mutex);
        while (current_count == BUFFER_SIZE) {
            pthread_cond_wait(&not_full, &mutex);
        }

        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        current_count++;

        printf("Producer produced: %d\n", item);

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);

        produced_count++;
        sleep(1);
    }
    printf("Producer has finished producing.\n");
    return NULL;
}

void *consumer(void *arg) {
    int item, consumed_count = 0;

    while (consumed_count < MAX_ITEMS) {
        pthread_mutex_lock(&mutex);

        if (current_count == 0) {
            // Instead of waiting, print message.
            printf("Buffer empty… consumer cannot consume now.\n");
            pthread_mutex_unlock(&mutex);
            sleep(1);
            continue;   // retry
        }

        item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        current_count--;

        printf("Consumer consumed: %d \n", item);

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);

        consumed_count++;
        sleep(1);
    }
    printf("Consumer has finished consuming.\n");
    return NULL;
}

int main() {
    pthread_t producer_thread, consumer_thread;

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    // Consumer created first → runs first
    pthread_create(&consumer_thread, NULL, consumer, NULL);
    pthread_create(&producer_thread, NULL, producer, NULL);

    pthread_join(consumer_thread, NULL);
    pthread_join(producer_thread, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    return 0;
}