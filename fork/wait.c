#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

pid_t pid;

int main(int argc, char **argv)
{
    pid_t pid_temp;
    char *msg = "none";

    /* 1. 실행 파일 이름 외에 추가 인자가 있으면 사용법을 출력하고 종료한다. */
    if (argc != 1) {
        printf("usage: %s\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* 2. 아직 부모만 있으므로, getpid()로 부모 PID를 저장하고 출력한다. */
    printf("[%d] running %s\n", pid = getpid(), argv[0]);

    /* 3. 자식을 만든다. 부모에는 자식 PID(양수), 자식에는 0을 반환한다.
     * 생성 실패 시 -1을 반환하고 자식은 없다. 부모와 자식의 실행 선후는
     * 정해져 있지 않으며, 성공하면 양쪽이 다음 줄부터 각각 실행한다. */
    pid_temp = fork();

    if (pid_temp == -1) {
        /* 생성 실패. errno에 해당하는 오류 메시지를 출력한다. */
        printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    } else if (pid_temp == 0) {
        /* 4-A. 자식 분기. 부모에게서 복사된 pid를 자기 PID로 바꾼다. */
        pid = getpid();
        msg = "this is child";
        sleep(3);

        /* 3초 뒤 분기 밖의 공통 출력으로 이동한다. */
    } else {
        /* 4-B. 부모 분기. 이쪽의 pid_temp에는 자식 PID가 들어 있다. */
        pid_t pid_wait;
        int status;

        msg = "this is parent";
        printf("[%d] waiting child's termination\n", pid);

#if 1 /* 5. 현재 빌드에서 사용하는 방법 */
        /* 자식이 살아 있으면 기다린다. 이미 종료했다면 바로 회수한다. */
        /* 성공하면 pid_wait에 자식 PID, status에 종료 정보가 들어온다. */
        /* status는 종료 코드/신호를 인코딩한 값이다. WIFEXITED(status)가
         * 참일 때 WEXITSTATUS(status)로 종료 코드를 얻는다.
         * 이 자식은 EXIT_SUCCESS로 종료하므로 보통 status도 0이다.
         * 실패 시 -1을 반환하며 status는 유효한 종료 정보가 아니다.
         * 기존 코드는 실패를 따로 처리하지 않고 아래에서 status를 출력한다. */
        pid_wait = wait(&status);
#endif

#if 0 /* 대안: 특정 자식을 지정하고 기다리기 */
        /* pid_temp로 자식을 지정한다. 옵션 0은 종료할 때까지 기다린다. */
        pid_wait = waitpid(pid_temp, &status, 0);
#endif

#if 0 /* 대안: 기다리지 않고 반복해서 확인하기 */
        for (;;) {
            pid_wait = waitpid(pid_temp, &status, WNOHANG);

            /* 0이면 아직 종료 전이다. 양수면 회수 성공, -1이면 오류다. */
            if (pid_wait)
                break;
        }
#endif

        /* 6. wait가 성공했다면 회수한 자식 PID와 종료 정보를 출력한다. */
        printf("[%d] pid %d has been terminated with status %#x\n",
               pid, pid_wait, status);
    }

    /* 7. 분기 밖이라 부모와 자식이 각각 실행한다. */
    /* 자식은 sleep(3) 뒤에, 부모는 wait() 반환 뒤에 이곳에 도착한다.
     * 자식의 pid_temp는 0, 부모의 pid_temp는 자식 PID다.
     * 이 예제는 exec를 호출하지 않아 자식도 마지막 printf를 실행한다. */
    printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n",
           pid, pid_temp, msg, getppid());
    printf("[%d] terminted\n", pid);

    /* 8. 각 프로세스가 자기 실행을 끝낸다. */
    return EXIT_SUCCESS;
}
