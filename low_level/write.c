#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void)
{
    int fd;
    char buf[] = "Hello World";
    ssize_t ret;

    fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // 버퍼에 있는 데이터를 파일에 저장한다.
    ret = write(fd, buf, strlen(buf));

    if(ret == -1) {
        perror("write");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("fd = %d\n", fd);
    printf("write size = %zd\n", ret);

    close(fd);

    return EXIT_SUCCESS;
}