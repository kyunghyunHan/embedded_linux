#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>


typedef void (*sighandler_t)(int); 
pid_t pid;


static void sigalrm_handler(int signo)
{
    (void)signo;

    printf("야다 시간초과 \n");
    _exit(2);
}

int main(int argc, char **argv)
{
	sighandler_t sig_ret;
	int tc= (pid_t)atoi(argv[1]);

	sig_ret = signal(SIGALRM, sigalrm_handler);
	if(sig_ret == SIG_ERR) {
		printf("[%d] not signal\n", pid);
		return EXIT_FAILURE;
	}

    srand((unsigned)time(NULL));

    char *line = NULL;
    size_t capacity = 0;
    int used[100] = {0};

    for (int i = 1; i <= 3; i++) {
        int a;
        do {
            a = 10 + rand() % 90;
        } while (used[a]);
        used[a] = 1;
        int b = 1 + rand() % 9;
        printf("[%d/%d] %d x %d = ? (%d초)\n",
               i, 3, a, b, tc);
        fflush(stdout);
        alarm(tc);  
        ssize_t length = getline(&line, &capacity, stdin);
        alarm(0);       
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