#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#include "shm.h"

pid_t pid;

int main(int argc, char **argv)
{
    int ret;                    // 함수 실행 결과
    size_t i;                   // 반복문 인덱스
    int id_shm;                 // 공유 메모리 ID
    struct shm_buf *shmbuf;     // 공유 메모리를 가리킬 포인터
    unsigned long cs = 0;       // 소비자가 직접 계산할 체크섬

    /* 1. 프로그램 실행 인자 확인 */
    if (argc != 1) {
        printf("usage: %s\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* 현재 프로세스의 PID 저장 및 출력 */
    printf("[%d] running %s\n", pid = getpid(), argv[0]);


    /* 2. 공유 메모리 생성 또는 기존 공유 메모리 ID 획득
     *
     * 생산자가 이미 KEY_SHM으로 공유 메모리를 생성했다면
     * 생산자와 동일한 공유 메모리 ID를 가져온다.
     *
     * KEY_SHM               : 공유 메모리 식별 키
     * sizeof(struct shm_buf): 공유 메모리 크기
     * 0666                  : 읽기/쓰기 권한
     * IPC_CREAT             : 없으면 생성
     */
    id_shm = shmget((key_t)KEY_SHM,
                    sizeof(struct shm_buf),
                    0666 | IPC_CREAT);

    if (id_shm == -1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 3. 공유 메모리를 현재 프로세스의 가상 주소 공간에 연결
     *
     * shmget()은 ID만 반환한다.
     * shmat()은 실제 접근 가능한 메모리 주소를 반환한다.
     *
     * 이제 shmbuf->status, shmbuf->buf, shmbuf->cs로
     * 생산자가 기록한 데이터에 접근할 수 있다.
     */
    shmbuf = shmat(id_shm, (void *)0, 0);

    if (shmbuf == (struct shm_buf *)-1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 4. 공유 메모리 데이터를 반복해서 읽는다. */
    for (;;) {

        /* 4-1. 데이터가 유효한지 확인
         *
         * 생산자가 데이터를 기록하면 STATUS_VALID로 설정한다.
         * 생산자가 종료할 때는 STATUS_INVALID로 설정한다.
         *
         * 유효하지 않으면 반복문을 종료한다.
         */
        if ((unsigned int)shmbuf->status != STATUS_VALID) {
            break;
        }


        /* 4-2. 소비자가 직접 체크섬 계산
         *
         * cs = 0으로 초기화한 뒤
         * 공유 메모리 구조체의 바이트를 하나씩 읽어서 더한다.
         *
         * 구조체 구성:
         * [ status ][ buf ][ padding ][ cs ]
         * └────── 체크섬 계산 범위 ──────┘
         *
         * 마지막 cs 필드는 계산에서 제외한다.
         *
         * unsigned char *로 형변환하는 이유:
         * 메모리를 1바이트 단위로 읽기 위해서이다.
         */
        for (i = 0, cs = 0;
             i < sizeof(struct shm_buf) - sizeof(unsigned long);
             i++) {

            cs += ((unsigned char *)shmbuf)[i];
        }


        /* 4-3. 생산자와 소비자의 체크섬 비교
         *
         * shmbuf->cs : 생산자가 계산하여 저장한 체크섬
         * cs         : 소비자가 방금 직접 계산한 체크섬
         *
         * 두 값이 다르면 데이터의 일관성이 깨진 것이다.
         *
         * EX21은 세마포어가 없기 때문에
         * 소비자가 읽는 도중 생산자가 데이터를 변경할 수 있다.
         */
        if (shmbuf->cs != cs) {

            printf("[%d] error: invalid checksum "
                   "(checksum=%lu, calculated=%lu)\n",
                   pid, shmbuf->cs, cs);

            break;
        }


        /* 4-4. 체크섬이 일치하면 공유 메모리 데이터 출력
         *
         * shmbuf->buf : 생산자가 기록한 시간 문자열
         * shmbuf->cs  : 생산자가 기록한 체크섬
         */
        printf("[%d] time=%s, checksum=%lu\n",
               pid, shmbuf->buf, shmbuf->cs);


        /* 4-5. 약 1초 대기 후 반복문 처음으로 이동
         *
         * 1,000,000us = 1초
         *
         * 대기하는 동안에도 생산자는 계속 실행할 수 있다.
         * usleep()이 없어도 경쟁 상태는 발생할 수 있다.
         */
        usleep(1000000);
    }


    /* 5. 공유 메모리 연결 해제
     *
     * 현재 소비자 프로세스의 주소 공간에서
     * 공유 메모리 연결만 제거한다.
     *
     * 공유 메모리 자체는 삭제되지 않는다.
     */
    ret = shmdt(shmbuf);

    if (ret == -1) {
        printf("[%d] error: %s (%d)\n",
               pid, strerror(errno), __LINE__);
        return EXIT_FAILURE;
    }


    /* 6. 소비자 프로세스 종료 */
    printf("[%d] terminted\n", pid);

    return EXIT_SUCCESS;
}