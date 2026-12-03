//SIGTERM을 받았는데 자식이 계속 실행되는 경우
#define _POSIX_C_SOURCE 200809L

#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t received_signal = 0;

static void handle_signal(int signo)
{
    /* 핸들러에서는 받은 시그널 번호만 기록한다. */
    received_signal = signo;
}

int main(void)
{
    pid_t child = fork();

    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        struct sigaction action = {0};
        action.sa_handler = handle_signal;
        sigemptyset(&action.sa_mask);

        if (sigaction(SIGTERM, &action, NULL) == -1) {
            perror("sigaction");
            return 1;
        }

        puts("[child] SIGTERM 보내기 전");

        if (raise(SIGTERM) != 0) {
            fputs("raise 실패\n", stderr);
            return 1;
        }

        printf("[child] SIGTERM 처리 후 계속 실행, signal=%d\n",
               (int)received_signal);
        return 7;
    }

    int status;
    if (waitpid(child, &status, 0) == -1) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status)) {
        printf("[parent] 정상 종료, exit=%d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("[parent] 시그널로 종료, signal=%d\n", WTERMSIG(status));
    }

    return 0;
}