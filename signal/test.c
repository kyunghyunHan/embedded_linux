#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

enum { TIME_LIMIT = 5, MAX_TRIES = 3, TIMEOUT_EXIT = 2 };

static void on_alarm(int signo)
{
    (void)signo;

    static const char message[] = "\n야다! 시간 초과!\n";
    (void)write(STDOUT_FILENO, message, sizeof(message) - 1);
    _exit(TIMEOUT_EXIT);
}

int main(void)
{
    struct sigaction action = {0};
    action.sa_handler = on_alarm;
    sigemptyset(&action.sa_mask);

    if (sigaction(SIGALRM, &action, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    srand((unsigned)time(NULL));

    char *line = NULL;
    size_t capacity = 0;
    int used[100] = {0};

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        // 앞에서 쓴 두 자리 수는 다시 쓰지 않는다.
        int a;
        do {
            a = 10 + rand() % 90;
        } while (used[a]);
        used[a] = 1;

        int b = 1 + rand() % 9;

        printf("[%d/%d] %d x %d = ? (%d초)\n",
               attempt, MAX_TRIES, a, b, TIME_LIMIT);
        fflush(stdout);

        alarm(TIME_LIMIT);  // 4번 alarm.c: 5초 뒤 SIGALRM 예약
        ssize_t length = getline(&line, &capacity, stdin);
        alarm(0);           // 한 줄을 받았으니 이번 문제의 알람 취소

        if (length == -1) {
            puts("입력이 끝났습니다.");
            free(line);
            return EXIT_FAILURE;
        }

        errno = 0;
        char *end;
        long answer = strtol(line, &end, 10);
        int valid = errno == 0 && end != line;

        while (isspace((unsigned char)*end))
            end++;

        if (valid && *end == '\0' && answer == a * b) {
            puts("정답! 알람 해제 성공!");
            free(line);
            return EXIT_SUCCESS;
        }

        puts("오답!");
    }

    puts("3번 모두 틀렸습니다. 알람 해제 실패!");
    free(line);
    return EXIT_FAILURE;
}