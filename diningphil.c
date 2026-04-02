#include<stidio.h>
#include<unistd.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>

sem_t *chopsticks;
sem_t room;
int p,c;

void eat(void phil){
    printf("Philosopher %d is eating!", phil);
}

void *philosopher(void *num){
    int phil = *(int *)num;

    sem_wait(&room);

    int left = phil % c;
    int right = (phil + 1) % c;

    if (phil%2==0){
        sem_wait(&chopsticks[right]);
        sem_wait(&chopsticks[left]);

    }
    else{
        sem_wait(&chopsticks[left]);
        sem_wait(&chopsticks[right]);
    }
    eat(phil);
    sleep(2);
    printf("Philosoper is done eating...");
    
    sem_post(&chopsticks[right]);
    sem_post(&chopsticks[left]);
    sem_post(&room);
}
int main(){
    printf("Enter number of philosophers: ");
    scanf("%d", &p);
    printf("Enter number of chopsticks: ");
    scanf("%d",&c);

    pthread_t pid[p];
    int a[p];
    
    chopsticks=malloc(c * sizeof(sem_t));
    for (int i=0; i<c; i++){
        sem_init(&chopsticks[i], 0, 1);
    }
    sem_init(&room, 0, c/2);

    for (int i=0; i<p; i++){
        a[i]=i;
        pthread_create(&tid[i], NULL, philosopher,&a[i] );
    }
    for (int i=0; i<p; i++){
        pthread_join(a[i], NULL);
    }
    for (int i=0; i<c; i++){
        sem_destroy(&chopsticks[i]);
    }
    
    sem_destroy(&room);
    free(chopsticks);

    return 0;
}