/* 생산자와 소비자가 동일한 메모리 배치와 키를 사용하기 위한 공통 정의.
 * EX21과 EX22가 같은 키를 쓰므로 각 실험을 따로 실행하고 끝나면 자원을 삭제한다.
 */
/* shmget()에서 같은 공유 메모리를 찾는 키. 반환되는 id_shm과는 다르다. */
#define KEY_SHM 0x2222

/* 상태 표시는 데이터 유효 여부만 나타낸다. 그 자체로 잠금 기능은 없다. */
#define STATUS_INVALID 0
#define STATUS_VALID 0xbeafbeaf

#define TIMEOUT 30 /* 생산자가 시작한 뒤 종료 여부를 판단하는 기준 시간(초) */
#define MAX_BUF 64 /* 시간 문자열을 담을 버퍼의 바이트 수 */

struct shm_buf {
	int status; /* STATUS_VALID이면 읽을 데이터가 있음, INVALID이면 소비자 종료 */
	char buf[MAX_BUF]; /* "초.마이크로초" 형태의 시간 문자열 */
	unsigned long cs; /* cs 필드 앞 바이트들의 합: 데이터 일관성 검사에 사용 */
};

