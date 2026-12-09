#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#include "sem.h"

pid_t pid;

int main(int argc, char **argv)
{
    int ret;       // 함수 실행 결과
    int id_sem;    // 세마포어 집합 ID


    /* 1. 프로그램 실행 인자 확인
     *
     * ./semctl SETVAL
     * ./semctl IPC_RMID
     *
     * argv[0] : ./semctl
     * argv[1] : SETVAL 또는 IPC_RMID
     */
    if (argc != 2) {
        printf("usage: %s {command}\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* 현재 프로세스 PID 저장 및 출력 */
    printf("[%d] running %s %s\n",
           pid = getpid(), argv[0], argv[1]);


    /* 2. 세마포어 생성 및 ID 획득
     *
     * KEY_SEM   : 세마포어 식별 키 (0x1111)
     * 1         : 세마포어 개수
     * 0666      : 읽기 및 변경 권한
     * IPC_CREAT : 세마포어가 없으면 생성
     *
     * 생산자와 소비자도 동일한 KEY_SEM을 사용하므로
     * 같은 세마포어 집합의 ID를 가져온다.
     *
     * 아직 초기값 1은 설정하지 않은 상태이다.
     */
    id_sem = semget((key_t)KEY_SEM, 1, 0666 | IPC_CREAT);

    if (id_sem == -1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 3. SETVAL 명령어 처리
     *
     * ./semctl SETVAL
     *
     * strcmp()는 두 문자열이 같으면 0을 반환한다.
     */
    if (strcmp(argv[1], "SETVAL") == 0) {

        /* 세마포어 관리에 사용하는 공용체 */
        union semun su;

        /* 세마포어 초기값을 1로 지정
         *
         * 1 : 프로세스 진입 가능
         * 0 : 다른 프로세스가 잠금을 획득한 상태
         *
         * su.val에 값을 넣는 것만으로는
         * 실제 커널의 세마포어 값이 변경되지 않는다.
         */
        su.val = 1;


        /* 3-1. 커널의 세마포어 초기값 설정
         *
         * id_sem : 세마포어 집합 ID
         * 0      : 집합 안의 0번 세마포어
         * SETVAL : 값을 설정하는 명령
         * su     : 설정할 값이 들어 있는 공용체
         *
         * 이 함수가 실행되면 실제 세마포어 값이 1이 된다.
         */
        ret = semctl(id_sem, 0, SETVAL, su);

        if (ret == -1) {
            printf("[%d] error: %s (%d)\n",
                   pid, strerror(errno), __LINE__);
            return EXIT_FAILURE;
        }

        printf("[%d] SETVAL OK\n", pid);
    }


    /* 4. IPC_RMID 명령어 처리
     *
     * ./semctl IPC_RMID
     *
     * 생산자와 소비자가 작업을 모두 마친 후 실행한다.
     */
    else if (strcmp(argv[1], "IPC_RMID") == 0) {

        /* 커널에서 세마포어 집합 전체 삭제
         *
         * id_sem   : 삭제할 세마포어 집합 ID
         * 0        : IPC_RMID에서는 무시되는 인자
         * IPC_RMID : IPC 자원 삭제 명령
         */
        ret = semctl(id_sem, 0, IPC_RMID);

        if (ret == -1) {
            printf("[%d] error: %s (%d)\n",
                   pid, strerror(errno), __LINE__);
            return EXIT_FAILURE;
        }

        printf("[%d] IPC_RMID OK\n", pid);
    }


    /* 5. 세마포어 관리 프로그램 종료
     *
     * SETVAL 실행 후 프로그램이 종료되어도
     * 생성된 세마포어는 커널에 남아 있다.
     *
     * IPC_RMID를 호출해야 세마포어가 삭제된다.
     */
    printf("[%d] terminated\n", pid);

    return EXIT_SUCCESS;
}