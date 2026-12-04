#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char **argv)  
{
	int ret;
	
	if(argc != 1) {
		printf("usage: %s\n", argv[0]);
		return EXIT_FAILURE;
	}
	/* 1. 현재 프로그램이 시작 문구를 출력한다. */
	printf("running %s\n", argv[0]);

	/* 2. system()은 자식 프로세스에서 셸(/bin/sh -c)로 명령을 실행하고
	 * 그 종료를 기다린 뒤 호출한 프로그램으로 돌아온다. exec와 달리
	 * 호출한 프로그램 자체가 외부 명령으로 교체되지는 않는다.
	 * command와 ret 줄은 이 프로그램이, 프로세스 목록은 ps가 출력한다. */
	printf("command = ps ax\n");
	ret = system("ps ax");
	/* ret는 셸의 종료 코드/신호를 인코딩한 대기 상태이며 종료 코드 자체가 아니다.
	 * WIFEXITED(ret)가 참일 때만 WEXITSTATUS(ret)로 종료 코드를 해석한다.
	 * system 자체의 실패는 -1이다. 아래 기존 출력은 이런 조건을 검사하지 않는다. */
	printf("-> ret = %#x (%#x)\n", ret, WEXITSTATUS(ret));

	/* 3. 셸이 ls -l을 실행한다. 파일 목록은 ls가 출력하고,
	 * 명령이 끝나면 이 프로그램이 ret를 출력한다. */
	printf("command = ls -l\n");
	ret = system("ls -l");
	printf("-> ret = %#x (%#x)\n", ret, WEXITSTATUS(ret));

	/* 4. 셸은 wrong이라는 명령에 command라는 인자를 전달하려 한다.
	 * 해당 명령이 없으면 셸이 표준 오류로 메시지를 내고 보통 127로 종료한다.
	 * 이 경우에도 system()은 반환하므로 다음 명령을 계속 실행한다. */
	printf("command = wrong command\n");
	ret = system("wrong command");
	printf("-> ret = %#x (%#x)\n", ret, WEXITSTATUS(ret));

	/* 5. 외부 sleep 명령이 약 3초 대기한다. 호출한 프로그램도 system()에서
	 * 기다리므로 ret 줄은 명령 종료 후 출력된다. */
	printf("command = sleep 3\n");
	ret = system("sleep 3");
	printf("-> ret = %#x (%#x)\n", ret, WEXITSTATUS(ret));

	/* 6. 기존 안내 문구는 /bin이지만 실제 명령은 /etc를 조회한다.
	 * 셸이 파이프와 리다이렉션을 처리하여 init이 포함된 이름을
	 * 실행 시 현재 디렉터리의 init.txt에 저장한다(생성 또는 덮어쓰기).
	 * 따라서 이 명령의 검색 결과는 화면에 출력되지 않는다.
	 * 셸의 종료 코드는 보통 마지막 grep의 것으로, 일치 0/불일치 1이다. */
	printf("command = ls /bin | grep init\n");
	ret = system("ls /etc | grep init > init.txt");
	printf("-> ret = %#x (%#x)\n", ret, WEXITSTATUS(ret));

	/* 7. 각 명령의 성공 여부와 별개로 이 프로그램은 EXIT_SUCCESS로 종료한다.
	 * 이 파일에는 마지막 terminted printf가 없다. */
	return EXIT_SUCCESS;
}

