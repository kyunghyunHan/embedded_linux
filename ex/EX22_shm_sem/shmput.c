/* EX22 생산자: EX21의 공유 메모리 갱신 구간에 세마포어 잠금을 추가한다.
 * 실행 순서: ./semctl SETVAL -> ./shmput -> 다른 터미널에서 ./shmget.
 * 흐름: 잠금 -> 시간/상태/체크섬 갱신 -> 잠금 해제. 약 30초 후 종료 상태를 기록한다.
 * 이 예제는 반복문의 usleep이 주석 처리되어 있어 쉬지 않고 계속 갱신한다.
 * 실험 종료 후 ./shmctl IPC_RMID 와 ./semctl IPC_RMID 로 자원을 정리한다.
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
#include <sys/time.h>

#include "sem.h"
#include "shm.h"

/* 로그에서 여러 프로세스를 구별하기 위한 PID. getpid()로 현재 값을 저장한다. */
pid_t pid;

int main(int argc, char **argv) 
{
	int ret;
	int id_shm;
	struct shm_buf *shmbuf;
	size_t i;
	struct timeval tv;
	time_t start_time;
	int first = 1;
	unsigned long cs;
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
		/* 현재 시각을 초(tv_sec)와 마이크로초(tv_usec)로 얻는다. */
		if(gettimeofday(&tv, NULL) == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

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

		/* 첫 반복의 초 값을 시작 시각으로 저장하고, 이후에는 경과 시간을 확인한다. */
		if(first) {
			first = 0;
			start_time = tv.tv_sec;
		}
		else {
			/* 경과 초가 TIMEOUT보다 커지면 종료 상태를 기록한다. 정확히 30초 타이머는 아니다. */
			if(tv.tv_sec - start_time > TIMEOUT) {
				shmbuf->status = STATUS_INVALID;
				break;
			}
		}

		/* 시간을 문자열로 기록한다. %06lu는 마이크로초를 앞의 0을 포함해 6자리로 만든다. */
		sprintf(shmbuf->buf, "%lu.%06lu", (unsigned long)tv.tv_sec, (unsigned long)tv.tv_usec);
		/* 읽을 데이터가 있음을 표시한다. EX21에서는 이 표시만으로 갱신 전체를 보호할 수 없다. */
		shmbuf->status = STATUS_VALID;
		/* cs 필드를 제외한 앞쪽 바이트를 unsigned char로 읽어 모두 더한다.
		 * 이 계산은 cs가 구조체 끝에 있는 현재 배치를 전제로 하며, 앞쪽 패딩도 합산한다.
		 * 문자열만 검사하는 것이 아니라 status와 버퍼 전체도 검사한다. */
		for(i=0, cs=0; i<sizeof(struct shm_buf)-sizeof(unsigned long); i++) {
			cs += ((unsigned char *)shmbuf)[i];
		}
		/* 문자열과 상태를 반영한 체크섬을 마지막에 저장한다. */
		shmbuf->cs = cs;

		/* 잠금 해제(V): 값을 1 증가시켜 기다리는 다른 프로세스가 진입할 수 있게 한다. */
		sb.sem_num = 0;
		sb.sem_op = 1;
		sb.sem_flg = SEM_UNDO;
		ret = semop(id_sem, &sb, 1);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}

		/* 현재 대기는 비활성화되어 있다. 생산자는 잠금을 풀자마자 다음 갱신을 시도한다. */
		//usleep(100000);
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

