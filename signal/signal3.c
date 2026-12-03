#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static void handler(int signo)
{
    (void)signo;
    (void)write(STDOUT_FILENO, "H\n", 2);
}

int main(void)
{
    struct sigaction action = {0};
    sigset_t mask;

    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);

    if (sigaction(SIGUSR1, &action, NULL) == -1 ||
        sigprocmask(SIG_BLOCK, &mask, NULL) == -1) {
        perror("signal setup");
        return 1;
    }

    printf("PID=%ld · SIGUSR1 차단 중 · Enter로 차단 해제\n",
           (long)getpid());
    fflush(stdout);
    getchar();

    if (sigprocmask(SIG_UNBLOCK, &mask, NULL) == -1) {
        perror("sigprocmask");
        return 1;
    }

    puts("차단 해제 완료 · Enter로 종료");
    fflush(stdout);
    getchar();
    return 0;
}