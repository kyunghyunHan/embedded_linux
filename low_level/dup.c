#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd1, fd2;
    char a, b;

    fd1 = open("test.txt", O_RDONLY);

    if(fd1 == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    // 동일한 열린 파일 객체를 가리키는 FD 생성
    fd2 = dup(fd1);

    if(fd2 == -1) {
        perror("dup");
        close(fd1);
        return EXIT_FAILURE;
    }

    if(read(fd1, &a, 1) != 1 ||
       read(fd2, &b, 1) != 1) {
        fprintf(stderr, "read failed\n");
        close(fd1);
        close(fd2);
        return EXIT_FAILURE;
    }

    printf("fd1 = %d, data = %c\n", fd1, a);
    printf("fd2 = %d, data = %c\n", fd2, b);

    close(fd1);
    close(fd2);

    return EXIT_SUCCESS;
}