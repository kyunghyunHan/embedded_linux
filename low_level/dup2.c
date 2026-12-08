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

    // STDOUT(1번)을 test.txt에 연결
    if(dup2(fd, STDOUT_FILENO) == -1) {
        perror("dup2");
        close(fd);
        return EXIT_FAILURE;
    }

    if(fd != STDOUT_FILENO)
        close(fd);

    printf("Hello World\n");

    return EXIT_SUCCESS;
}