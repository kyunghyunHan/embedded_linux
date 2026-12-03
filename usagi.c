#define _POSIX_C_SOURCE 200809L

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    static const char *const lyrics[] = {
        "하이얏하아",
        "푸루 푸루 얏하아",
        "이·이·이·얏하",
        "푸루루루루루루룻",
        "이~야 야하 야하",
        "우~라",
        "핫 핫핫야아",
        "우 라아",
        "이야 야하 야하",
        "우~라",
        "푸룻 푸룻 푸룻",
        "우 라아",
        "(하...)",
        "이야 야하 야하",
        "우~라",
        "핫 핫핫야아",
        "우 라아",
        "(예에 예에)",
        "야아 (야)",
        "핫 (하)",
        "우라아 (예에)",
        "야하 (예에)",
        "우라 (예에)",
        "하 하 하 (예에)",
        "이야아아아아앗하아!!!",
        "(핫 핫 핫 핫)",
        "하이얏하아",
        "이·이·이·얏하",
    };

    const size_t count = sizeof(lyrics) / sizeof(lyrics[0]);
    size_t next = count;  // count이면 재생 대기 상태

    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGUSR1);
    sigaddset(&signals, SIGUSR2);
    sigaddset(&signals, SIGALRM);

    if (sigprocmask(SIG_BLOCK, &signals, NULL) == -1) {
        perror("sigprocmask");
        return EXIT_FAILURE;
    }

    printf("대기 중 · PID=%ld · SIGUSR1 시작 / SIGUSR2 종료\n",
           (long)getpid());
    fflush(stdout);

    for (;;) {
        int signo;
        int err = sigwait(&signals, &signo);
        if (err != 0) {
            fprintf(stderr, "sigwait: %s\n", strerror(err));
            return EXIT_FAILURE;
        }

        if (signo == SIGUSR2) {
            alarm(0);
            puts("랩 종료!");
            return EXIT_SUCCESS;
        }

        if (signo == SIGUSR1 && next == count) {
            puts("  ∩   ∩");
            puts(" ( •ᴗ• )  ♫");
            next = 0;
        } else if (signo != SIGALRM || next == count) {
            continue;
        }

        puts(lyrics[next++]);
        fflush(stdout);

        if (next < count)
            alarm(1);
    }
}