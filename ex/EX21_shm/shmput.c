#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/time.h>

#include "shm.h"

pid_t pid;

int main(int argc, char **argv)
{
    int ret;                    // 함수 실행 결과
    int id_shm;                 // 공유 메모리 ID
    struct shm_buf *shmbuf;     // 공유 메모리를 가리키는 포인터
    size_t i;                   // 반복문 인덱스

    struct timeval tv;          // 현재 시간 (초, 마이크로초)
    time_t start_time;          // 프로그램 시작 시간
    int first = 1;              // 첫 번째 반복인지 확인
    unsigned long cs;           // 생산자가 계산할 체크섬


    /* 1. 프로그램 실행 인자 확인 */
    if (argc != 1) {
        printf("usage: %s\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* 현재 프로세스 PID 저장 및 출력 */
    printf("[%d] running %s\n", pid = getpid(), argv[0]);


    /* 2. 공유 메모리 생성 또는 기존 공유 메모리 ID 획득
     *
     * KEY_SHM               : 공유 메모리 식별 키
     * sizeof(struct shm_buf): 공유 메모리 크기
     * 0666                  : 읽기/쓰기 권한
     * IPC_CREAT             : 없으면 생성
     *
     * 소비자도 동일한 KEY_SHM을 사용하므로
     * 같은 공유 메모리를 가져올 수 있다.
     */
    id_shm = shmget((key_t)KEY_SHM,
                    sizeof(struct shm_buf),
                    0666 | IPC_CREAT);

    if (id_shm == -1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 3. 공유 메모리를 현재 프로세스 주소 공간에 연결
     *
     * shmget()은 공유 메모리 ID를 반환한다.
     * shmat()은 접근할 수 있는 가상 주소를 반환한다.
     *
     * 이제 shmbuf 포인터를 통해 데이터를 기록할 수 있다.
     */
    shmbuf = shmat(id_shm, (void *)0, 0);

    if (shmbuf == (struct shm_buf *)-1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 4. 공유 메모리에 데이터를 반복해서 기록 */
    for (;;) {

        /* 4-1. 현재 시간 획득
         *
         * gettimeofday()가 tv 구조체에 시간을 저장한다.
         *
         * tv.tv_sec  : 1970년부터 경과한 초
         * tv.tv_usec : 초 미만의 마이크로초
         */
        if (gettimeofday(&tv, NULL) == -1) {
            printf("[%d] error: %s (%d)\n",
                   pid, strerror(errno), __LINE__);
            return EXIT_FAILURE;
        }


        /* 4-2. 최초 실행 시간 저장
         *
         * 첫 번째 반복에서는 first가 1이다.
         * 현재 시간을 start_time에 저장하고
         * first를 0으로 변경한다.
         *
         * 이후 반복에서는 else 부분을 실행한다.
         */
        if (first) {
            first = 0;
            start_time = tv.tv_sec;
        }
        else {

            /* 현재 시간 - 시작 시간 = 경과 시간
             *
             * TIMEOUT(30)을 초과하면
             * 공유 메모리의 상태를 INVALID로 변경하고 종료한다.
             *
             * 소비자는 INVALID 상태를 확인하면 종료한다.
             */
            if (tv.tv_sec - start_time > TIMEOUT) {
                shmbuf->status = STATUS_INVALID;
                break;
            }
        }


        /* 4-3. 현재 시간을 공유 메모리에 기록
         *
         * sprintf()는 시간을 문자열로 변환한다.
         *
         * 예시:
         * tv.tv_sec  = 1796792400
         * tv.tv_usec = 1234
         *
         * shmbuf->buf = "1796792400.001234"
         *
         * %06lu : 앞에 0을 채워 최소 6자리로 출력
         */
        sprintf(shmbuf->buf, "%lu.%06lu",
                (unsigned long)tv.tv_sec,
                (unsigned long)tv.tv_usec);


        /* 4-4. 데이터 유효 상태 설정
         *
         * 소비자가 데이터를 읽을 수 있도록
         * status를 STATUS_VALID로 변경한다.
         *
         * 주의: 이 시점에는 체크섬이 아직 갱신되지 않았다.
         */
        shmbuf->status = STATUS_VALID;


        /* 4-5. 체크섬 계산
         *
         * cs를 0으로 초기화한다.
         *
         * 공유 메모리 구조체:
         *
         * [ status ][ buf ][ padding ][ cs ]
         * |------ 체크섬 계산 범위 ------|
         *
         * 마지막 cs 필드를 제외하고
         * 나머지 데이터를 1바이트씩 읽어서 더한다.
         *
         * unsigned char *로 형변환하는 이유:
         * 메모리를 1바이트 단위로 접근하기 위해서이다.
         */
        for (i = 0, cs = 0;
             i < sizeof(struct shm_buf) - sizeof(unsigned long);
             i++) {

            cs += ((unsigned char *)shmbuf)[i];
        }


        /* 4-6. 계산된 체크섬을 공유 메모리에 저장
         *
         * cs         : 생산자가 직접 계산한 지역 변수
         * shmbuf->cs : 소비자도 접근할 수 있는 공유 데이터
         *
         * 소비자는 동일한 방식으로 체크섬을 계산한 후
         * 이 값과 비교한다.
         */
        shmbuf->cs = cs;


        /* 4-7. 약 0.1초 대기 후 다음 반복 실행
         *
         * 100,000us = 0.1초
         *
         * 다음 반복에서는 현재 시간과 체크섬을
         * 다시 계산하여 기존 데이터를 덮어쓴다.
         */
        usleep(100000);
    }


    /* 5. 공유 메모리 연결 해제
     *
     * 현재 생산자 프로세스의 주소 공간에서
     * 공유 메모리 연결만 제거한다.
     *
     * 공유 메모리 자체를 삭제하려면
     * shmctl(IPC_RMID)을 별도로 호출해야 한다.
     */
    ret = shmdt(shmbuf);

    if (ret == -1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 6. 생산자 프로세스 종료 */
    printf("[%d] terminted\n", pid);

    return EXIT_SUCCESS;
}