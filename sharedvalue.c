#include <stdio.h>
#include <pthread.h>

int sharedValue = 0;

void* increment(void* arg) {
    sharedValue++; 
    return NULL;
}

int main() {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Shared Value: %d\n", sharedValue);
    return 0;
}
