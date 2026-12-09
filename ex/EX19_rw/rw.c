/* EX19: 동기화 없이 같은 파일을 읽고 쓰면 생기는 경쟁 상태 실험.
 * 흐름: 문자 쓰기 -> 파일 닫기 -> 잠시 대기 -> 다시 열어 읽기 -> 일치 확인.
 * 같은 디렉터리에서 ./rw & ./rw & wait 로 여러 프로세스를 실행해 비교한다.
 * 대기 중 다른 프로세스가 파일을 덮어쓰면 내가 쓴 문자와 읽은 문자가 다를 수 있다.
 * 경쟁 상태는 실행 타이밍에 따라 발생하므로 매번 오류가 나지는 않는다.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>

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

        if(argc != 1) {
                printf("usage: %s\n", argv[0]);
                return EXIT_FAILURE;
        }
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	for(i=0; i<LOOP_COUNT; i++) {
		printf("[%d] LOOP %d\n", pid, i);
		/* 현재 작업 디렉터리의 test.txt를 읽기/쓰기 모드로 열고, 없으면 만든다.
		 * 매번 새로 열어 파일 위치가 0이므로 첫 바이트를 덮어쓴다. O_TRUNC는 없어 뒷부분은 남는다.
		 * 생성 권한 0777에는 프로세스의 umask가 적용된다. */
		 /*022 */
		fd = open(FILE_TEST, O_RDWR|O_CREAT, 0777);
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

		/* 다음 반복에서는 다음 문자 코드를 기록한다. */
		c1++;
	}

	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}
