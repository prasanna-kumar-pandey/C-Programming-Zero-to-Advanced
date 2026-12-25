/* Day 096 · Introduction to Multithreading with pthreads
 * Producer and consumer with a condition variable
 */
// Compile: gcc example_3.c -o example_3 -lpthread
// Run: ./example_3
#include <stdio.h>
#include <pthread.h>

#define ITEMS 5

int buffer, has_item = 0, done = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t changed = PTHREAD_COND_INITIALIZER;

void *producer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= ITEMS; i++) {
        pthread_mutex_lock(&m);
        while (has_item) pthread_cond_wait(&changed, &m);   /* wait until the slot is free */
        buffer = i * 100;
        has_item = 1;
        printf("produced %d\n", buffer);
        pthread_cond_signal(&changed);
        pthread_mutex_unlock(&m);
    }
    pthread_mutex_lock(&m);
    done = 1;
    pthread_cond_signal(&changed);
    pthread_mutex_unlock(&m);
    return NULL;
}

void *consumer(void *arg)
{
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&m);
        while (!has_item && !done) pthread_cond_wait(&changed, &m);  /* wait for an item */
        if (!has_item && done) { pthread_mutex_unlock(&m); break; }
        printf("          consumed %d\n", buffer);
        has_item = 0;
        pthread_cond_signal(&changed);
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

int main(void)
{
    pthread_t p, c;
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    printf("all items transferred\n");
    return 0;
}
