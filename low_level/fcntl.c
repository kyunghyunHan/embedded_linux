#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd;
    int flags;

    fd = open("test.txt", O_WRONLY | O_CREAT, 0644);

    if(fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // 기존 파일 상태 플래그 조회
    flags = fcntl(fd, F_GETFL);

    if(flags == -1) {
        perror("fcntl");
        close(fd);
        return EXIT_FAILURE;
    }

    // 기존 속성을 유지하면서 O_APPEND 추가
    if(fcntl(fd, F_SETFL, flags | O_APPEND) == -1) {
        perror("fcntl");
        close(fd);
        return EXIT_FAILURE;
    }

    if(write(fd, "Linux\n", 6) != 6) {
        fprintf(stderr, "write failed\n");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    return EXIT_SUCCESS;
}