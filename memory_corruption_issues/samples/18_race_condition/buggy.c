#include "demo.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

/*
 * BUG: race condition on shared memory — concurrent updates without sync.
 */
static int counter;

#ifdef _WIN32
static DWORD WINAPI worker(LPVOID arg)
{
    int n = *(int *)arg;
    int i;
    for (i = 0; i < n; i++) {
        counter = counter + 1; /* BAD: not atomic / not locked */
    }
    return 0;
}
#else
static void *worker(void *arg)
{
    int n = *(int *)arg;
    int i;
    for (i = 0; i < n; i++) {
        counter = counter + 1; /* BAD: not atomic / not locked */
    }
    return NULL;
}
#endif

int main(void)
{
    int iterations = 100000;
    int expected = iterations * 2;

    demo_banner("18 Race Condition — BUGGY");
    counter = 0;

#ifdef _WIN32
    {
        HANDLE t1;
        HANDLE t2;
        t1 = CreateThread(NULL, 0, worker, &iterations, 0, NULL);
        t2 = CreateThread(NULL, 0, worker, &iterations, 0, NULL);
        if (!t1 || !t2) {
            fprintf(stderr, "CreateThread failed\n");
            return 1;
        }
        WaitForSingleObject(t1, INFINITE);
        WaitForSingleObject(t2, INFINITE);
        CloseHandle(t1);
        CloseHandle(t2);
    }
#else
    {
        pthread_t t1;
        pthread_t t2;
        pthread_create(&t1, NULL, worker, &iterations);
        pthread_create(&t2, NULL, worker, &iterations);
        pthread_join(t1, NULL);
        pthread_join(t2, NULL);
    }
#endif

    printf("expected=%d  actual=%d\n", expected, counter);
    if (counter != expected) {
        demo_note("Lost updates detected — data race corrupted the counter.");
    } else {
        demo_note("No lost updates this run (races are timing-dependent).");
        demo_note("Re-run; mismatches are common without synchronization.");
    }

    return 0;
}
