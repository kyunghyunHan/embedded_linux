#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

static void *button_thread(void *arg)
{
    (void)arg;

    printf("[button] PID=%ld TID=%ld\n",
           (long)getpid(), (long)gettid());
    printf("다른 SSH 창에서 ps로 확인한 뒤 Enter를 누르세요.\n");
    getchar();

    return NULL;
}

int main(void)
{
    pthread_t thread;

    printf("[main]   PID=%ld TID=%ld\n",
           (long)getpid(), (long)gettid());

    int rc = pthread_create(&thread, NULL, button_thread, NULL);
    if (rc != 0) {
        fprintf(stderr, "pthread_create: error %d\n", rc);
        return 1;
    }

    return pthread_join(thread, NULL) != 0;
}

