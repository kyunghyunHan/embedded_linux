#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h> 

pid_t pid; 

int main(int argc, char **argv)
{
	int ret;

	if(argc != 1) {
		printf("usage: %s\n", argv[0]);
		return EXIT_FAILURE;
	}
	/* 1. 현재 프로세스의 PID를 저장하고 시작 문구를 출력한다.
	 * 이 예제에는 fork()가 없으므로 여기서 자식을 만들지 않는다. */
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

/* 2. #if 1인 A만 컴파일된다. B~D는 비교용이며 현재 실행되지 않는다.
 * exec 계열 함수는 성공하면 현재 프로그램을 교체하고 PID를 유지한다.
 * 성공 시 이 소스로 돌아오지 않으며 이후 출력은 ls가 수행한다. */
#if 1 /* A */
	/* A: 실행 파일의 절대 경로와 argv[0]="ls", argv[1]="-l"을 전달한다.
	 * 마지막 NULL은 가변 인자 목록의 끝을 나타낸다. */
	ret = execl("/bin/ls", "ls", "-l", NULL);
#endif

#if 0 /* B */
	/* B: 실행 파일은 여전히 /bin/ls다. "xxx"는 프로그램에 전달할 argv[0]이며,
	 * 실행 파일을 찾는 경로가 아니다. */
	ret = execl("/bin/ls", "xxx", "-l", NULL);
#endif

#if 0 /* C */
	/* C: execl()은 PATH를 검색하지 않는다. "ls"는 현재 디렉터리 기준 경로라
	 * 그 위치에 실행 가능한 ls가 없으면 실패한다. */
	ret = execl("ls", "ls", "-l", NULL);
#endif

#if 0 /* D */
	/* D: execlp()는 이름 ls를 PATH에서 찾아 실행한다. */
	ret = execlp("ls", "ls", "-l", NULL);
#endif

	/* 3. 선택한 exec가 실패한 경우에만 -1을 반환하여 여기에 도달한다.
	 * 성공 시에는 ret 출력과 마지막 terminted 출력 모두 실행되지 않는다.
	 * 실패해도 기존 코드는 마지막에 EXIT_SUCCESS를 반환한다. */
	printf("[%d] ret = %d\n", pid, ret);

	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

