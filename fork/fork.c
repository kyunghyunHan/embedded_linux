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
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

	pid_temp = fork();
    //얘는 실패햇을떄 
	if(pid_temp == -1) {
		printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	//자식인데 보통 자식이 먼저 시작
	else if(pid_temp == 0) {
		pid = getpid();
		msg = "this is child";
		sleep(3);
	}
	//부모
	else {
		msg = "this is parent";
		sleep(5);
	}

	printf("[%d] pid_temp = %d, msg = %s, ppid = %d\n", pid, pid_temp, msg, getppid());
	printf("[%d] terminted\n", pid);

	return EXIT_SUCCESS;
}

