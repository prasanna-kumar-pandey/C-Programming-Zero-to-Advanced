/* Day 089 · Type Qualifiers and inline: const, volatile, restrict
 * volatile: a flag changed by a signal handler
 * Compile: gcc example_2.c -o example_2 -lm
 * Run:     ./example_2      (Windows: example_2.exe)
 */
#include <stdio.h>
#include <signal.h>

/* The handler may run at any moment, so main must re-read the flag every time:
   volatile sig_atomic_t is the type the C standard guarantees for this. */
static volatile sig_atomic_t alarm_count = 0;

void handler(int sig)
{
    (void)sig;
    alarm_count++;
}

int main(void)
{
    signal(SIGINT, handler);        /* SIGINT is what Ctrl+C sends */
    for (int i = 0; i < 3; i++) {
        raise(SIGINT);              /* send the signal to ourselves */
        signal(SIGINT, handler);    /* some systems reset the handler after each signal */
    }
    printf("the signal handler ran %d times\n", (int)alarm_count);

    /* Typical embedded use (not runnable on a PC):
       #define GPIOA_IDR (*(volatile uint32_t *)0x40020010u)
       while ((GPIOA_IDR & (1u << 0)) == 0) { }   // wait for a button: must re-read the register each time */
    return 0;
}
