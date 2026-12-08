#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd;
    char buf[128];
    ssize_t ret;

    fd = open("test.txt", O_RDONLY);

    if(fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // 파일 시작점에서 6바이트 이동
    if(lseek(fd, 6, SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        return EXIT_FAILURE;
    }

    ret = read(fd, buf, sizeof(buf) - 1);

    if(ret == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    buf[ret] = '\0';

    printf("data = %s\n", buf);

    close(fd);

    return EXIT_SUCCESS;
}