/* 공유 메모리 관리 도구: ./shmctl IPC_STAT 또는 ./shmctl IPC_RMID 로 실행한다.
 * IPC_STAT: 키, 접근 권한, 크기 등 커널이 관리하는 정보를 조회한다.
 * IPC_RMID: 삭제를 예약한다. 마지막 프로세스가 연결을 끊으면 실제로 제거된다.
 * 이 도구도 IPC_CREAT를 사용하므로 해당 키의 메모리가 없으면 새로 만든다.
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
#include <time.h>

#include "shm.h"

/* 로그에서 여러 프로세스를 구별하기 위한 PID. getpid()로 현재 값을 저장한다. */
pid_t pid;

int main(int argc, char **argv) 
{
	int ret;
	int id_shm;
	struct shm_buf *shmbuf;
	struct shmid_ds dsbuf;

	if(argc != 2) {
		printf("usage: %s {command}\n", argv[0]);
		return EXIT_FAILURE;
	}
        printf("[%d] running %s %s\n", pid = getpid(), argv[0], argv[1]);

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
	
	if(strcmp(argv[1], "IPC_STAT") == 0) {
		/* 공유 데이터가 아닌 커널 관리 정보를 dsbuf에 복사한다. */
		ret = shmctl(id_shm, IPC_STAT, &dsbuf);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		printf("[%d] IPC_STAT OK\n", pid);
		/* 생성/조회에 사용한 키를 출력하여 OS별 ipc_perm 내부 필드 차이를 피한다. */
		printf("    shm_key=%#x\n", (unsigned int)KEY_SHM);
		printf("    shm_perm.mode=%#o\n", dsbuf.shm_perm.mode);
		printf("    shm_segsz=%zu\n", (size_t)dsbuf.shm_segsz);
	}
	else if(strcmp(argv[1], "IPC_RMID") == 0) {
		/* 삭제를 예약한다. 이 프로그램도 연결 중이므로 아래 shmdt 이후 제거될 수 있다. */
		ret = shmctl(id_shm, IPC_RMID, 0);
		if(ret == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		printf("[%d] IPC_RMID OK\n", pid);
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
