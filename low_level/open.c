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
    0 ->stdin 
    1 ->stdout
    2 ->stderr
    은 사용중 
    그래서 3번할당

    open은 사용하지 않는 FD중 가장 낮은 번호 반환

    
    
    */
    printf("fd = %d\n", fd);

    close(fd);

    return EXIT_SUCCESS;
}