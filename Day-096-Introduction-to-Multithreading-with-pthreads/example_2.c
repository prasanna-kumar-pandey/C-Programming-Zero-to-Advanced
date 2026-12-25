/* Day 096 · Introduction to Multithreading with pthreads
 * A race condition and the mutex that fixes it
 */
// Compile: gcc example_2.c -o example_2 -lpthread
// Run: ./example_2
#include <stdio.h>
#include <pthread.h>

#define LOOPS 100000

long counter = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *safe_increment(void *arg)
{
    (void)arg;
    for (int i = 0; i < LOOPS; i++) {
        pthread_mutex_lock(&lock);       /* only one thread at a time in here */
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

/* Without the mutex, two threads can read the same old value of counter,
   both add 1 and both write it back: one increment is lost.
   Running 4 unprotected threads typically ends far below 400000. */

int main(void)
{
    pthread_t t[4];
    for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, safe_increment, NULL);
    for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
    printf("counter = %ld (expected %d)\n", counter, 4 * LOOPS);
    pthread_mutex_destroy(&lock);
    return 0;
}
