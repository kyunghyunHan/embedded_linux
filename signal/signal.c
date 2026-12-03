#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h> 

typedef void (*sighandler_t)(int); 
pid_t pid;

void sigint_handler(int signal)
{
	printf("[%d] got signal %d\n", pid, signal);
}

int main(int argc, char **argv)
{ 
	sighandler_t sig_ret;

        if(argc != 1) {
                printf("usage: %s\n", argv[0]);
                return EXIT_FAILURE;
        }
	printf("[%d] running %s\n", pid = getpid(), argv[0]);

#if 0
    //바로 종료 x
	//Ctrl+C를 누르면 터미널의 포그라운드 작업에 전달되는 중단 시그널
	sig_ret = signal(SIGINT, sigint_handler);
	if(sig_ret == SIG_ERR) {
		printf("[%d] can't set signal handler\n", pid);
		return EXIT_FAILURE;
	}
#endif

#if 0
   //바로 종료댐 
   //SIG_DFL 프로세스 종료c
   //SIG_DFL 기본대로 동작
	sig_ret = signal(SIGINT, SIG_DFL);
	if(sig_ret == SIG_ERR) {
		printf("[%d] can't set signal handler\n", pid);
		return EXIT_FAILURE;
	}
#endif

#if 1
    //무시 SIG_IGN
	sig_ret = signal(SIGINT, SIG_IGN);
	//SIG_IGN 은 무시
	if(sig_ret == SIG_ERR) {
		printf("[%d] can't set signal handler\n", pid);
		return EXIT_FAILURE;//1
	}
#endif

	for(;;) {
		printf("[%d] sleeping 1 second\n", pid);
		sleep(1);
	}

	printf("[%d] terminated\n", pid);

	return EXIT_SUCCESS;
}


/*
 * SIGINT - Ctrl+C를 누르면 전달되는 시그널
 *
 * sigint_handler - 메시지를 출력한 뒤 원래 실행으로 돌아감
 * SIG_DFL        - 기본 동작 적용 (SIGINT는 프로세스 종료)
 * SIG_IGN        - 시그널 무시 (하던 작업 계속 실행)
 */