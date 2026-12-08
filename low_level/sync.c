#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd;

    fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    if(write(fd, "Hello World\n", 12) != 12) {
        fprintf(stderr, "write failed\n");
        close(fd);
        return EXIT_FAILURE;
    }

    // 시스템 전체의 변경된 파일 데이터를 동기화
    sync();

    printf("sync completed\n");

    close(fd);

    return EXIT_SUCCESS;
}