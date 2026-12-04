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
	/* 1. 부모가 자신의 PID를 저장하고 시작 문구를 출력한다. */
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	/* 2. 부모에는 자식 PID(양수), 자식에는 0, 생성 실패 시 -1을 반환한다.
	 * 성공하면 부모와 자식이 각각 다음 줄부터 실행하며 선후는 정해져 있지 않다. */
	pid_temp = fork();

	if(pid_temp == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	else if(pid_temp == 0) {
		char command[64];

		/* 3-A. 자식은 자신의 PID를 저장하고 부모보다 길게 5초 쉰다.
		 * 보통 이 사이 부모가 먼저 종료하여 자식이 고아 프로세스가 된다.
		 * 그러면 OS의 재부모화 정책에 따라 다른 프로세스가 새 부모가 된다.
		 * 리눅스에서는 보통 PID 1 또는 자식 회수자로 지정된 조상이다. */
		pid = getpid();
		msg = "this is child";
		sleep(5);

		/* 4-A. 자식이 빈 줄을 출력하고 셸을 통해 ps -ef를 실행한다.
		 * system()은 명령이 끝날 때까지 기다린 뒤 자식의 이 코드로 돌아온다.
		 * ps 출력은 외부 명령이 만든 것으로, 아래 자식의 printf와 구별한다. */
		printf("\n");
		sprintf(command, "ps -ef");
		system(command);
	}
	else {
		/* 3-B. 부모는 3초 쉰 뒤 공통 출력을 하고 자식을 기다리지 않고 종료한다.
		 * sleep 시간 차이는 의도한 흐름이며 실제 실행 순서를 보장하지는 않는다. */
		msg = "this is parent";
		sleep(3);
	}

	/* 5. 부모와 자식 모두 마지막 두 printf를 실행한다.
	 * 부모의 pid_temp는 자식 PID, 자식의 pid_temp는 0이다.
	 * 자식의 getppid()에는 부모가 먼저 종료했다면 새 부모 PID가 나온다. */
	printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n", pid, pid_temp, msg, getppid());
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}
