#include "demo.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

/*
 * FIX: protect shared data with a mutex.
 */
static int counter;

#ifdef _WIN32
static CRITICAL_SECTION lock;

static DWORD WINAPI worker(LPVOID arg)
{
    int n = *(int *)arg;
    int i;
    for (i = 0; i < n; i++) {
        EnterCriticalSection(&lock);
        counter = counter + 1;
        LeaveCriticalSection(&lock);
    }
    return 0;
}
#else
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg)
{
    int n = *(int *)arg;
    int i;
    for (i = 0; i < n; i++) {
        pthread_mutex_lock(&lock);
        counter = counter + 1;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
#endif

int main(void)
{
    int iterations = 100000;
    int expected = iterations * 2;

    demo_banner("18 Race Condition — FIXED");
    counter = 0;

#ifdef _WIN32
    InitializeCriticalSection(&lock);
    {
        HANDLE t1;
        HANDLE t2;
        t1 = CreateThread(NULL, 0, worker, &iterations, 0, NULL);
        t2 = CreateThread(NULL, 0, worker, &iterations, 0, NULL);
        if (!t1 || !t2) {
            fprintf(stderr, "CreateThread failed\n");
            DeleteCriticalSection(&lock);
            return 1;
        }
        WaitForSingleObject(t1, INFINITE);
        WaitForSingleObject(t2, INFINITE);
        CloseHandle(t1);
        CloseHandle(t2);
    }
    DeleteCriticalSection(&lock);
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
    if (counter == expected) {
        demo_note("Mutex serialized updates — counter is correct.");
    } else {
        demo_note("Unexpected mismatch.");
    }

    return 0;
}
