#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd;

    fd = creat("test.txt", 0644);

    if(fd == -1) {
        perror("creat");
        return EXIT_FAILURE;
    }

    printf("fd = %d\n", fd);

    close(fd);

    return EXIT_SUCCESS;
}