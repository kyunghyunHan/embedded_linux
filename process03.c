#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t child = fork();

    if (child == -1) {
        perror("fork");
        return 1;
    }

    if (child == 0) {
        printf("[child] PID=%ld, 나 자신에게 SIGTERM 보냄\n",
               (long)getpid());
        fflush(stdout);
        //커널이 자식을 종료
       // raise(SIGTERM);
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

/*
[parent] 시그널로 종료, signal=15


*/

/*
 * 첫 번째 실행 (자식 PID 3326)
 *   raise(SIGTERM)을 실행하면 자식이 자기 자신에게 SIGTERM을 보낸다.
 *   SIGTERM의 기본 동작으로 자식이 종료되어 return 7까지 실행되지 않는다.
 *   부모 출력: [parent] 시그널로 종료, signal=15
 *
 * 두 번째 실행 (자식 PID 3408)
 *   raise(SIGTERM)을 주석 처리하면 자식이 return 7로 정상 종료한다.
 *   부모 출력: [parent] 정상 종료, exit=7
 *
 * 두 번째에도 "SIGTERM 보냄"이 찍히는 이유는 printf()가 그대로 있기 때문이다.
 * printf()는 문장을 출력하고, raise(SIGTERM)이 실제로 시그널을 보낸다.
 *
 * 부모는 waitpid()로 자식의 종료 상태를 status에 받는다.
 *   WIFSIGNALED(status)가 참이면 WTERMSIG(status)로 시그널 번호 15를 읽는다.
 *   WIFEXITED(status)가 참이면 WEXITSTATUS(status)로 종료 코드 7을 읽는다.
 */