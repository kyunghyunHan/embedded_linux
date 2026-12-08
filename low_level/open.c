#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(void)
{
    int fd;
    
    fd = open("test.txt", O_RDONLY);

    if(fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }
    /*
    
    
    */
    printf("fd = %d\n", fd);

    close(fd);

    return EXIT_SUCCESS;
}