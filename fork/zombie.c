#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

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
	 * 성공하면 양쪽이 다음 줄부터 각각 실행하며 선후는 정해져 있지 않다. */
	pid_temp = fork();

	if(pid_temp == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	else if(pid_temp == 0) {
		/* 3-A. 자식은 자신의 PID로 갱신하고 3초 뒤 공통 출력 후 종료한다. */
		pid = getpid();
		msg = "this is child";
		sleep(3);
	}
	else {
		pid_t pid_wait;
		int status;
		char command[64];

		msg = "this is parent";

		/* 3-B. 부모는 5초 쉰다. 자식이 먼저 종료하면 wait()로 회수할 때까지
		 * 종료 정보가 남아 좀비가 된다. sleep만으로 실행 순서가 보장되지는 않는다. */
		sleep(5);
		/* 4. 부모가 system()으로 ps ax를 실행하고 명령 종료까지 기다린다.
		 * 외부 ps 명령이 출력한 목록에서 좀비 자식을 관찰할 수 있다.
		 * system()이 기다리는 셸과 이 예제에서 fork()한 자식은 서로 다르다. */
		sprintf(command, "ps ax");
		system(command);

		printf("[%d] waiting child's termination\n", pid);
		/* 5. 종료한 자식을 회수한다. 이미 종료했다면 바로 반환한다.
		 * 성공 시 pid_wait는 자식 PID, status는 종료 코드/신호를 인코딩한 값이다.
		 * 정상 종료 여부는 WIFEXITED(status), 종료 코드는 WEXITSTATUS(status)로
		 * 확인한다. 이 예제의 자식은 return EXIT_SUCCESS로 종료해 보통 status가 0이다.
		 * 실패 시 -1을 반환하며 status는 유효한 종료 정보가 아니다.
		 * 기존 코드는 실패를 별도로 처리하지 않고 status를 출력한다. */
		pid_wait = wait(&status);
		printf("[%d] pid %d has been terminated with status %#x\n", pid, pid_wait, status);
	}

	/* 6. 자식은 3초 휴식 뒤, 부모는 자식 회수 뒤 마지막 두 printf를 실행한다.
	 * 자식의 pid_temp는 0, 부모의 pid_temp는 자식 PID다.
	 * msg와 pid는 프로세스마다 별도로 보관되며 ppid는 각자의 부모 PID다. */
	printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n", pid, pid_temp, msg, getppid());
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

