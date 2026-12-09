/* EX22 소비자: 공유 메모리를 읽고 검사하는 동안 생산자의 쓰기를 막는다.
 * 먼저 ./semctl SETVAL 로 초기화하고, ./shmput 이 데이터를 쓴 뒤 실행한다.
 * 흐름: 잠금 -> 상태 확인 -> 체크섬 검증/출력 -> 잠금 해제 -> 1초 대기.
 * status가 유효하지 않거나 체크섬이 틀리면 잠금을 가진 채 반복문을 빠져나가므로,
 * 반복문 아래에서 잠금을 한 번 해제하고 공유 메모리 연결을 끊는다.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#include "shm.h"
#include "sem.h"

/* 로그에서 여러 프로세스를 구별하기 위한 PID. getpid()로 현재 값을 저장한다. */
pid_t pid;

int main(int argc, char **argv) 
{
	int ret;
	size_t i;
	int id_shm;
	struct shm_buf *shmbuf;
	unsigned long cs = 0;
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

	/* 구조체 하나 크기의 공유 메모리를 찾거나 생성한다. 아직 포인터로 접근할 수는 없다. */
	id_shm = shmget((key_t)KEY_SHM, sizeof(struct shm_buf), 0666|IPC_CREAT);
	if(id_shm == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}

	/* 커널의 공유 메모리를 현재 프로세스 주소 공간에 연결한다.
	 * 주소 0은 연결 주소를 커널이 선택하게 하며, 마지막 0은 읽기/쓰기를 허용한다.
	 * 실패 반환값은 NULL이 아니라 (void *)-1이다. */
	shmbuf = shmat(id_shm, (void *)0, 0);
	if(shmbuf == (struct shm_buf *)-1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}

	for(;;) {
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

		/* 유효 상태가 아니면 종료한다. 생산자 시작 전 또는 종료 후에도 이 경로로 나온다. */
		if((unsigned int)shmbuf->status != STATUS_VALID) {
			break;
		}

		/* cs 필드를 제외한 앞쪽 바이트를 unsigned char로 읽어 모두 더한다.
		 * 이 계산은 cs가 구조체 끝에 있는 현재 배치를 전제로 하며, 앞쪽 패딩도 합산한다.
		 * 문자열만 검사하는 것이 아니라 status와 버퍼 전체도 검사한다. */
		for(i=0, cs=0; i<sizeof(struct shm_buf)-sizeof(unsigned long); i++) {
			cs += ((unsigned char *)shmbuf)[i];
		}
		/* 생산자가 저장한 체크섬과 직접 계산한 값을 비교한다.
		 * EX21에서는 읽는 중 쓰기가 끼어들 수 있다. EX22는 같은 잠금으로 이를 막는다. */
		if(shmbuf->cs != cs) {
			printf("[%d] error: invalid checksum (checksum=%lu, calculated=%lu)\n", pid, shmbuf->cs, cs);
			break;
		}
		
		printf("[%d] time=%s, checksum=%lu\n", pid, shmbuf->buf, shmbuf->cs);

		/* 잠금 해제(V): 값을 1 증가시켜 기다리는 다른 프로세스가 진입할 수 있게 한다. */
		sb.sem_num = 0;
		sb.sem_op = 1;
		sb.sem_flg = SEM_UNDO;
		ret = semop(id_sem, &sb, 1);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 약 1초 간격으로 읽는다. EX22에서는 잠금을 풀고 대기하여 생산자가 쓸 수 있다. */
		usleep(1000000);
	}

	/* break는 잠금을 가진 상태에서 실행된다. 루프 안의 해제를 건너뛰었으므로 여기서 해제한다. */
	sb.sem_num = 0;
	sb.sem_op = 1;
	sb.sem_flg = SEM_UNDO;
	ret = semop(id_sem, &sb, 1);
	if(ret == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}

	/* 현재 프로세스의 연결만 해제한다. 자원 삭제는 shmctl의 IPC_RMID로 별도 요청한다. */
	ret = shmdt(shmbuf);
	if(ret == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

