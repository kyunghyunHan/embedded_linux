/* 세마포어 관리 도구: ./semctl SETVAL 또는 ./semctl IPC_RMID 로 실행한다.
 * SETVAL: 0번 세마포어 값을 1로 설정하여 한 프로세스씩 진입하도록 준비한다.
 * IPC_RMID: 세마포어 집합을 커널에서 삭제한다. 사용 중인 프로세스가 끝난 뒤 실행한다.
 * 초기화는 작업 시작 전에 한 번만 한다. 실행 도중 값을 재설정하면 잠금 규칙이 깨진다.
 */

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

/* 로그에서 여러 프로세스를 구별하기 위한 PID. getpid()로 현재 값을 저장한다. */
pid_t pid;

int main(int argc, char **argv)
{
	int ret;
	int id_sem;

        if(argc != 2) {
                printf("usage: %s {command}\n", argv[0]);
                return EXIT_FAILURE;
        }
        printf("[%d] running %s %s\n", pid = getpid(), argv[0], argv[1]);

	/* 동일한 키의 세마포어 1개짜리 집합을 가져오고, 없으면 생성한다.
	 * 0666은 읽기/변경 권한이며, 이 호출은 잠금용 초기값 1을 설정하지 않는다.
	 * 작업 전에 관리 도구의 SETVAL 명령으로 초기화해야 한다. */
	id_sem = semget((key_t)KEY_SEM, 1, 0666|IPC_CREAT);
	if(id_sem == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	
	if(strcmp(argv[1], "SETVAL") == 0) {
		union semun su;
		/* 1은 진입 가능한 자리가 하나라는 뜻. -1로 획득하면 0이 되어 다른 프로세스는 기다린다. */
		su.val = 1;
		/* 집합 안의 0번 세마포어 값을 su.val로 설정한다. */
		ret = semctl(id_sem, 0, SETVAL, su);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		printf("[%d] SETVAL OK\n", pid);
	}
	else if(strcmp(argv[1], "IPC_RMID") == 0) {
		/* 세마포어 집합 전체 삭제. IPC_RMID에서는 추가 인수의 값은 사용하지 않는다. */
		ret = semctl(id_sem, 0, IPC_RMID);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		printf("[%d] IPC_RMID OK\n", pid);
	}

	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}
