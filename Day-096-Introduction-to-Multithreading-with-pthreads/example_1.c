/* Day 096 · Introduction to Multithreading with pthreads
 * Splitting a sum across 4 threads
 */
// Compile: gcc example_1.c -o example_1 -lpthread
// Run: ./example_1
#include <stdio.h>
#include <pthread.h>

#define N 4000000
#define THREADS 4

static double data[N];

typedef struct { int start, end; double partial; } Job;

void *worker(void *arg)
{
    Job *job = arg;
    double s = 0;
    for (int i = job->start; i < job->end; i++)
        s += data[i];
    job->partial = s;                     /* each thread writes only its own Job: no race */
    return NULL;
}

int main(void)
{
    for (int i = 0; i < N; i++) data[i] = (i % 100) * 0.5;

    pthread_t th[THREADS];
    Job jobs[THREADS];
    for (int t = 0; t < THREADS; t++) {
        jobs[t].start = t * (N / THREADS);
        jobs[t].end = (t + 1) * (N / THREADS);
        pthread_create(&th[t], NULL, worker, &jobs[t]);
    }
    double total = 0;
    for (int t = 0; t < THREADS; t++) {
        pthread_join(th[t], NULL);        /* wait, then combine */
        total += jobs[t].partial;
    }
    printf("total = %.1f (computed by %d threads)\n", total, THREADS);
    return 0;
}
