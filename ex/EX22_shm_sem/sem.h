/* 관련 프로세스들이 같은 세마포어 집합을 찾기 위해 공유하는 키.
 * EX20과 EX22가 같은 키를 쓰므로 두 실험을 동시에 실행하면 서로 영향을 준다.
 * key는 검색용 이름이며, semget()이 반환하는 id_sem은 커널 자원 식별자이다.
 */
#define KEY_SEM 0x1111

/* semctl()의 명령별 추가 인수. 명령에 맞는 멤버 하나를 채워 전달한다. */
#include <sys/sem.h>

/* macOS는 시스템 헤더가 semun을 제공한다. glibc Linux에서는 직접 정의한다. */
#ifdef _SEM_SEMUN_UNDEFINED
union semun {
	int val;    /* SETVAL: 설정할 세마포어 값 */
	struct semid_ds *buf;    /* IPC_STAT/IPC_SET: 관리 정보 구조체 */
	unsigned short *array;  /* GETALL/SETALL: 전체 값 배열 */
	struct seminfo *__buf;  /* IPC_INFO: Linux 전용 정보 구조체 */
};
#endif
