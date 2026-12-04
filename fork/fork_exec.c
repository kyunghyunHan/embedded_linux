#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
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
	/* 1. 아직 자식이 없으므로, 부모의 PID를 저장하고 시작 문구를 출력한다. */
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	/* 2. 자식을 만든다. 이후 부모와 자식은 각각 fork() 다음부터 실행한다.
	 * 부모의 pid_temp에는 자식 PID(양수), 자식의 pid_temp에는 0이 들어간다.
	 * 생성 실패 시에는 부모에게 -1이 반환되고 자식은 생기지 않는다.
	 * 부모와 자식 중 어느 쪽이 먼저 실행될지는 정해져 있지 않다. */
	pid_temp = fork();

	if(pid_temp == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	else if(pid_temp == 0) {
		int ret;
		/* 3. 자식은 복사받은 pid 값을 자신의 실제 PID로 갱신한다. */
		pid = getpid();
		msg = "this is child";
		printf("[%d] changing process to 'ls -l'\n", pid);
		/* 4. PATH에서 ls를 찾아 인자 "ls", "-l"로 실행한다.
		 * 성공하면 새 프로세스를 만들지 않고 현재 자식의 프로그램을
		 * ls로 교체하므로 PID와 부모 PID는 유지된다.
		 * 성공한 execlp()는 돌아오지 않으므로 아래 ret 출력과
		 * 이 소스의 마지막 printf들은 자식에서 실행되지 않는다.
		 * 실패한 경우에만 -1을 반환하여 아래 코드로 계속 진행한다. */
		ret = execlp("ls", "ls", "-l", NULL);
		printf("[%d] ret = %d\n", pid, ret);
	}
	else {
		pid_t pid_wait;
		int status;

		msg = "this is parent";
		printf("[%d] waiting child's termination\n", pid);
		/* 5. 부모는 자식(ls)의 종료를 기다리고 종료 정보를 회수한다.
		 * 자식이 이미 종료했다면 기다리지 않고 바로 회수할 수 있다.
		 * 성공하면 pid_wait에는 종료한 자식의 PID가 들어가고,
		 * status에는 종료 코드나 종료 신호 등이 인코딩된 값이 들어간다.
		 * status 자체가 종료 코드는 아니다. WIFEXITED(status)가 참일 때
		 * WEXITSTATUS(status)로 종료 코드를 얻는다(정상 종료 코드 0이면 status도 0).
		 * wait()가 실패하면 -1을 반환하며 status는 유효한 종료 정보가 아니다.
		 * 기존 코드는 이 실패를 따로 처리하지 않고 그대로 출력한다. */
		pid_wait = wait(&status);
		printf("[%d] pid %d has been terminated with status %#x\n", pid, pid_wait, status);
	}

	/* 6. execlp()와 wait()가 성공한 흐름에서는 부모만 여기 도달한다.
	 * 부모는 자식 PID와 "this is parent"를 출력하고 마지막 종료 문구도 출력한다.
	 * execlp()가 실패했다면 자식도 여기 도달하여 pid_temp 0과
	 * "this is child" 및 마지막 종료 문구를 출력한다. */
	printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n", pid, pid_temp, msg, getppid());
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

