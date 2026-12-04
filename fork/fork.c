#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

pid_t pid; 

int main(int argc, char **argv) 
{
	pid_t pid_temp;	
	char *msg = "none";

	if(argc != 1) {
		printf("usage: %s\n", argv[0]);
		return EXIT_FAILURE;
}
	/* 1. 부모가 자기 PID를 저장하고 시작 문구를 출력한다. */
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	/* 2. 부모에는 자식 PID(양수), 자식에는 0을 반환한다.
	 * 두 프로세스는 독립된 메모리로 이 줄 다음부터 각각 실행한다.
	 * 부모와 자식 중 누가 먼저 실행될지는 정해져 있지 않다. */
	pid_temp = fork();
    /* -1이면 생성 실패이며, 자식은 만들어지지 않는다. */
	if(pid_temp == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	/* 3-A. 자식은 복사받은 pid를 자신의 PID로 갱신하고 3초 쉰다.
	 * 자식에서 바꾼 pid와 msg는 부모의 변수에 영향을 주지 않는다. */
	else if(pid_temp == 0) {
		pid = getpid();
		msg = "this is child";
		sleep(3);
	}
	/* 3-B. 부모는 자기 PID를 유지하고 5초 쉰다. sleep은 자식 회수가 아니다.
	 * 여기에는 wait()가 없어, 자식이 먼저 종료하면 부모 종료 전까지
	 * 종료 정보가 회수되지 않은 좀비 상태로 남을 수 있다. */
	else {
		msg = "this is parent";
		sleep(5);
	}

	/* 4. 부모와 자식 모두 아래 두 printf를 실행한다.
	 * 자식은 pid_temp 0과 "this is child", 부모는 자식 PID와
	 * "this is parent"를 출력한다. ppid는 출력 시점의 부모 PID다.
	 * 보통 자식이 먼저 출력하지만 sleep만으로 순서를 보장하지는 않는다. */
	printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n", pid, pid_temp, msg, getppid());
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

