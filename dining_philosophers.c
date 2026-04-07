#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t forks[2];

void* philosopher(void* num) {
    int id = *(int*)num;
    int left_fork = id;
    int right_fork = (id + 1) % 2;

    while (1) {
        printf("Philosopher %d is thinking...\n", id);
        sleep(1);

        if (left_fork < right_fork) {
            pthread_mutex_lock(&forks[left_fork]);
            pthread_mutex_lock(&forks[right_fork]);
        } else {
            pthread_mutex_lock(&forks[right_fork]);
            pthread_mutex_lock(&forks[left_fork]);
        }

        printf("Philosopher %d is eating.\n", id);
        sleep(1);

        pthread_mutex_unlock(&forks[left_fork]);
        pthread_mutex_unlock(&forks[right_fork]);
        printf("Philosopher %d finished eating and dropped their forks.\n", id);
    }
}

int main() {
    pthread_t phils[2];
    int ids[2] = {0, 1};

    pthread_mutex_init(&forks[0], NULL);
    pthread_mutex_init(&forks[1], NULL);

    pthread_create(&phils[0], NULL, philosopher, &ids[0]);
    pthread_create(&phils[1], NULL, philosopher, &ids[1]);

    pthread_join(phils[0], NULL);
    pthread_join(phils[1], NULL);

    return 0;
}
