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

    // FD를 통해 최대 127바이트를 읽는다.
    ret = read(fd, buf, sizeof(buf) - 1);

    if(ret == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    buf[ret] = '\0';

    printf("fd = %d\n", fd);
    printf("read size = %zd\n", ret);
    printf("data = %s\n", buf);

    close(fd);

    return EXIT_SUCCESS;
}