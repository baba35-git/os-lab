#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0;

// Semaphores
sem_t empty;             // Counts empty slots
sem_t full;              // Counts filled slots

// Mutex lock
pthread_mutex_t mutex;   // Protects shared buffer

// Producer function
void *producer(void *arg)
{
    int item;

    for (int i = 1; i <= 5; i++)
    {
        item = i;

        sem_wait(&empty);  // Wait if buffer is full

        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        printf("Producer produced: %d\n", item);

        in = (in + 1) % SIZE;

        pthread_mutex_unlock(&mutex);

        sem_post(&full);   // Increase filled slots

        sleep(1);
    }

    return NULL;
}

// Consumer function
void *consumer(void *arg)
{
    int item;

    for (int i = 1; i <= 5; i++)
    {
        sem_wait(&full);   // Wait if buffer is empty

        pthread_mutex_lock(&mutex);

        item = buffer[out];
        printf("Consumer consumed: %d\n", item);

        out = (out + 1) % SIZE;

        pthread_mutex_unlock(&mutex);

        sem_post(&empty);  // Increase empty slots

        sleep(2);
    }

    return NULL;
}

int main(void)
{
    pthread_t prod, cons;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create threads
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    // Destroy semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}
