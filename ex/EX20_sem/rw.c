/* EX20: EX19의 파일 읽기/쓰기 구간을 System V 세마포어로 보호한다.
 * 먼저 ./semctl SETVAL 로 값을 1로 초기화한 뒤 ./rw 를 여러 개 실행한다.
 * 흐름: 잠금(-1) -> 쓰기 -> 대기 -> 읽기/비교 -> 잠금 해제(+1).
 * 모든 참여 프로세스가 같은 세마포어를 사용해야 상호 배제가 성립한다.
 * 실험을 마친 뒤 ./semctl IPC_RMID 로 커널의 세마포어를 삭제한다.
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

#define FILE_TEST "./test.txt"
#define LOOP_COUNT 50

/* 로그에서 여러 프로세스를 구별하기 위한 PID. getpid()로 현재 값을 저장한다. */
pid_t pid;

int main(int argc, char **argv)
{
	int ret;
	int i;
	/* c1은 이번에 쓸 문자, c2는 파일에서 실제로 읽은 문자이다. */
	char c1 = 'A';
	char c2;
	int fd;
	int id_sem;
	struct sembuf sb;

        if(argc != 1) {
                printf("usage: %s\n", argv[0]);
                return EXIT_FAILURE;
        }
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	/* 동일한 키의 세마포어 1개짜리 집합을 가져오고, 없으면 생성한다.
	 * 0666은 읽기/변경 권한이며, 이 호출은 잠금용 초기값 1을 설정하지 않는다.
	 * 작업 전에 관리 도구의 SETVAL 명령으로 초기화해야 한다. */
	id_sem = semget((key_t)KEY_SEM, 1, 0666|IPC_CREAT);
	if(id_sem == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	
	for(i=0; i<LOOP_COUNT; i++) {
		printf("[%d] LOOP %d\n", pid, i);

		/* 잠금 획득(P): 집합의 0번 값을 1 감소시킨다. 값이 0이면 가능해질 때까지 대기한다.
		 * SEM_UNDO는 프로세스 종료 시 남아 있는 증감량을 커널이 되돌리게 한다.
		 * semop의 마지막 인수 1은 적용할 sembuf 연산의 개수이다. */
		sb.sem_num = 0;
		sb.sem_op = -1;
		sb.sem_flg = SEM_UNDO;
		ret = semop(id_sem, &sb, 1);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 현재 작업 디렉터리의 test.txt를 읽기/쓰기 모드로 열고, 없으면 만든다.
		 * 매번 새로 열어 파일 위치가 0이므로 첫 바이트를 덮어쓴다. O_TRUNC는 없어 뒷부분은 남는다.
		 * 생성 권한 0777에는 프로세스의 umask가 적용된다. */
		fd = open(FILE_TEST, O_RDWR|O_CREAT, 0777);
		/* open의 반환값 fd로 파일 열기 실패를 검사한다. */
		if(fd == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		/* c1의 주소에서 문자 1바이트를 파일에 쓴다. */
		ret = write(fd, &c1, sizeof(char));
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		ret = close(fd);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 0~499999마이크로초 대기. EX19는 이 사이 다른 프로세스가 덮어쓸 수 있다.
		 * EX20은 잠금을 유지하므로 같은 세마포어를 쓰는 다른 프로세스가 진입하지 못한다. */
		usleep(rand()%500000);

		/* 파일을 다시 열면 읽기 위치도 처음으로 돌아간다. */
		fd = open(FILE_TEST, O_RDWR);
		/* open의 반환값 fd로 파일 열기 실패를 검사한다. */
		if(fd == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		/* 첫 바이트를 c2에 읽는다. 반환값은 읽은 바이트 수이며 0은 EOF이다.
		 * 현재 코드는 -1만 검사하므로, 정상적으로 1바이트를 읽었는지까지 검사하지는 않는다. */
		ret = read(fd, &c2, sizeof(char));
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		ret = close(fd);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 내가 쓴 문자와 읽은 문자가 다르면 일관성이 깨진 것으로 보고 종료한다. */
		if(c1 != c2) {
			printf("[%d] error: not same (%d)\n", pid,  __LINE__);
			return EXIT_FAILURE;
		}
		/* 잠금 해제(V): 값을 1 증가시켜 기다리는 다른 프로세스가 진입할 수 있게 한다. */
		sb.sem_num = 0;
		sb.sem_op = 1;
		sb.sem_flg = SEM_UNDO;
		ret = semop(id_sem, &sb, 1);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 다음 반복에서는 다음 문자 코드를 기록한다. */
		c1++;
	}

	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}
