# Day 096 · Introduction to Multithreading with pthreads

_Preprocessor and Advanced C_

## Threads
A **thread** is an independent flow of execution inside a program. Threads share the same memory (globals, heap), so they can work on different parts of a job in parallel on multi-core CPUs.

## POSIX threads (pthreads)
Available on Linux, macOS and Windows with MinGW/MSYS2. Link with `-lpthread` (or `-pthread`).
```c
#include <pthread.h>
pthread_t t;
pthread_create(&t, NULL, worker, &arg);   // start worker(&arg) in a new thread
pthread_join(t, NULL);                    // wait for it to finish
```

## Race conditions and mutexes
If two threads update the same variable at the same time, updates can be **lost** (a data race — undefined behaviour). Protect shared data:
```c
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_lock(&lock);   counter++;   pthread_mutex_unlock(&lock);
```
Or give each thread its own partial result and combine them at the end (best: no sharing at all).

C11 also has `<threads.h>` (`thrd_create`, `mtx_lock`) and `<stdatomic.h>` (`atomic_int`), but pthreads are more widely available.

## Other concurrency tools
Condition variables, semaphores, thread pools; OpenMP (`#pragma omp parallel for`, compile with `-fopenmp`) makes parallel loops very easy.

## Examples

### Example 1: Splitting a sum across 4 threads  ([`example_1.c`](example_1.c))

```c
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
```

### Example 2: A race condition and the mutex that fixes it  ([`example_2.c`](example_2.c))

```c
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
```

### Example 3: Producer and consumer with a condition variable  ([`example_3.c`](example_3.c))

```c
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
```

## Practice

1. Remove the mutex from example 2 and run it several times. What values do you get?
2. Count the primes below 10 million using 4 threads (each takes a range).
3. Measure the speed-up of example 1 with 1, 2, 4 and 8 threads.
4. Rewrite example 1 with OpenMP: `#pragma omp parallel for reduction(+:total)` and `-fopenmp`.

---

[⬅ Day 095](../Day-095-Static-and-Dynamic-Libraries/README.md) · [🏠 Home](../README.md) · [Day 097 ➡](../Day-097-Complexity-Analysis-Big-O-Notation/README.md)
